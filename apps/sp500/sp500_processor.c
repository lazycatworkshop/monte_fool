/*
 * sp500_processor.c - S&P 500 Data Converter (Streaming Version)
 *
 * Converts S&P 500 daily data into return datasets (daily, monthly, yearly, or
 * decade rolling) using an incremental, bounded-memory processing pipeline.
 */

#include <getopt.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LINE_LENGTH 512
#define DECADE_WINDOW 10

/* Data structure for a single S&P 500 daily record */
struct sp500_record {
	struct tm date;
	double close;
	double open;
	double high;
	double low;
	double volume;
};

/* State tracking for streaming intervals */
struct stream_state {
	int current_year;
	int current_month;
	double interval_start_price;
	int interval_trading_days;
	struct sp500_record prev_record;
	int has_prev_record;

	/* Circular buffer states for moving 10-year total */
	double history_prices[DECADE_WINDOW];
	int history_years[DECADE_WINDOW];
	int buffer_count;
	int buffer_head;
};

#define MIN_FINANCIAL_EPSILON 1e-4

static inline int is_safe_denominator(double price)
{
	if (price < MIN_FINANCIAL_EPSILON)
		return 0;
	if (!isfinite(price))
		return 0;
	return 1;
}

/* Function prototypes */
static int process_stream(const char *return_type);
static int parse_date(const char *date_str, struct tm *date);
static int parse_csv_line(char *line, struct sp500_record *record);
static int is_complete_month(int year, int month, int last_day);
static int is_complete_year(int last_month, int last_day);
static void print_usage(FILE *out, const char *program_name);

int main(int argc, char *argv[])
{
	const char *return_type = NULL;
	int opt;

	while ((opt = getopt(argc, argv, "t:h")) != -1) {
		switch (opt) {
		case 't':
			return_type = optarg;
			break;
		case 'h':
			print_usage(stdout, argv[0]);
			return 0;
		default:
			print_usage(stderr, argv[0]);
			return 1;
		}
	}

	if (optind < argc) {
		fprintf(stderr, "%s: unexpected operand '%s'\n", argv[0],
			argv[optind]);
		print_usage(stderr, argv[0]);
		return 1;
	}

	if (return_type == NULL) {
		fprintf(stderr, "Error: Missing return type (-t option)\n");
		print_usage(stderr, argv[0]);
		return 1;
	}

	if (strcmp(return_type, "daily") != 0 &&
	    strcmp(return_type, "monthly") != 0 &&
	    strcmp(return_type, "yearly") != 0 &&
	    strcmp(return_type, "decade") != 0) {
		fprintf(stderr, "Error: Invalid return type '%s'\n",
			return_type);
		print_usage(stderr, argv[0]);
		return 1;
	}

	printf("period,return,start_price,end_price,trading_days\n");

	if (process_stream(return_type) != 0) {
		fprintf(stderr, "Error: Failed to process input\n");
		return 1;
	}

	return 0;
}

int parse_date(const char *date_str, struct tm *date)
{
	memset(date, 0, sizeof(struct tm));
	int year, month, day;
	if (sscanf(date_str, "%d-%d-%dT", &year, &month, &day) != 3) {
		if (sscanf(date_str, "%d-%d-%d", &year, &month, &day) != 3) {
			return -1;
		}
	}
	if (month < 1 || month > 12 || day < 1 || day > 31 || year < 1800)
		return -1;

	date->tm_year = year - 1900;
	date->tm_mon = month - 1;
	date->tm_mday = day;
	return 0;
}

/** safe_strsep - Mimic strsep function for portability
 *
 * @stringp: Pointer to the string to be tokenized
 * @delim: Delimiter characters
 *
 * C99 does not have strsep().
 *
 * Returns: Pointer to the next token, or NULL if no more tokens are available
 */
static char *safe_strsep(char **stringp, const char *delim)
{
	char *start = *stringp;
	if (start == NULL)
		return NULL;
	char *p = strpbrk(start, delim);
	if (p) {
		*p = '\0';
		*stringp = p + 1; /* Next */
	} else {
		*stringp = NULL; /* No more */
	}
	return start;
}

int parse_csv_line(char *line, struct sp500_record *record)
{
	char *remaining = line;
	char *token;

	token = safe_strsep(&remaining, ",");
	if (!token || parse_date(token, &record->date) != 0)
		return -1;
	token = safe_strsep(&remaining, ",");
	if (!token || *token == '\0')
		return -1;
	record->close = atof(token);
	token = safe_strsep(&remaining, ",");
	if (!token || *token == '\0')
		return -1;
	record->open = atof(token);
	token = safe_strsep(&remaining, ",");
	if (!token || *token == '\0')
		return -1;
	record->high = atof(token);
	token = safe_strsep(&remaining, ",");
	if (!token || *token == '\0')
		return -1;
	record->low = atof(token);
	token = safe_strsep(&remaining, ",");
	if (!token || *token == '\0')
		return -1;
	record->volume = atof(token);
	return 0;
}

/* Internal helper to execute and output moving totals from the circular buffer
 */
static void process_yearly_end_state(struct stream_state *state, int year_ended,
				     double close_price, long *periods_counter)
{
	/* If our moving window has a valid baseline 10 slots behind, calculate
	 * return */
	if (state->buffer_count == DECADE_WINDOW) {
		double old_price = state->history_prices[state->buffer_head];
		int old_year = state->history_years[state->buffer_head];

		if (is_safe_denominator(old_price)) {
			double r = (close_price - old_price) / old_price;
			/* Format: "StartYear-EndYear" */
			printf("%04d-%04d,%.6f,%.2f,%.2f,%s\n", old_year,
			       year_ended, r, old_price, close_price, "N/A");
			(*periods_counter)++;
		}
	}

	/* Overwrite/Insert into the circular buffer */
	state->history_prices[state->buffer_head] = close_price;
	state->history_years[state->buffer_head] = year_ended;

	/* Progress head pointer circularly */
	state->buffer_head = (state->buffer_head + 1) % DECADE_WINDOW;
	if (state->buffer_count < DECADE_WINDOW) {
		state->buffer_count++;
	}
}

int process_stream(const char *return_type)
{
	FILE *file = stdin;
	char line[MAX_LINE_LENGTH];
	struct sp500_record curr_record;

	/* Initialize state explicitly including ring buffer tracking variables
	 */
	struct stream_state state = {.current_year = -1,
				     .current_month = -1,
				     .has_prev_record = 0,
				     .buffer_count = 0,
				     .buffer_head = 0};
	long total_records = 0;
	long total_periods_generated = 0;

	if (fgets(line, sizeof(line), file) == NULL) {
		fprintf(stderr,
			"Error: Empty input or failed to read header\n");
		return -1;
	}

	int is_first_record = 1;

	while (fgets(line, sizeof(line), file)) {
		int len = strlen(line);
		if (len == MAX_LINE_LENGTH - 1 && line[len - 1] != '\n') {
			fprintf(stderr, "CRITICAL ERROR: Line size buffer "
					"limit breached.\n");
			return -1;
		}
		line[strcspn(line, "\n")] = 0;
		if (parse_csv_line(line, &curr_record) != 0)
			continue;
		total_records++;

		int rec_year = curr_record.date.tm_year + 1900;
		int rec_month = curr_record.date.tm_mon + 1;

		if (is_first_record) {
			if (strcmp(return_type, "monthly") == 0) {
				if (curr_record.date.tm_mday > 3)
					continue;
			} else if (strcmp(return_type, "yearly") == 0 ||
				   strcmp(return_type, "decade") == 0) {
				if (rec_month != 1 ||
				    curr_record.date.tm_mday > 3)
					continue;
			}

			state.current_year = rec_year;
			state.current_month = rec_month;
			state.interval_start_price = curr_record.close;
			state.interval_trading_days = 1;
			state.prev_record = curr_record;
			state.has_prev_record = 1;
			is_first_record = 0;
			continue;
		}

		if (strcmp(return_type, "daily") == 0) {
			if (state.has_prev_record &&
			    is_safe_denominator(state.prev_record.close)) {
				double r = (curr_record.close -
					    state.prev_record.close) /
					   state.prev_record.close;
				printf("%04d-%02d-%02d,%.6f,%.2f,%.2f,1\n",
				       rec_year, rec_month,
				       curr_record.date.tm_mday, r,
				       state.prev_record.close,
				       curr_record.close);
				total_periods_generated++;
			}
		} else if (strcmp(return_type, "monthly") == 0) {
			if (rec_year != state.current_year ||
			    rec_month != state.current_month) {
				if (state.current_year != -1 &&
				    state.interval_trading_days > 0) {
					if (is_safe_denominator(
						    state.interval_start_price)) {
						double r =
							(state.prev_record
								 .close -
							 state.interval_start_price) /
							state.interval_start_price;
						printf("%04d-%02d,%.6f,%.2f,%."
						       "2f,%d\n",
						       state.current_year,
						       state.current_month, r,
						       state.interval_start_price,
						       state.prev_record.close,
						       state.interval_trading_days);
						total_periods_generated++;
					}
				}
				state.current_year = rec_year;
				state.current_month = rec_month;
				state.interval_start_price = curr_record.close;
				state.interval_trading_days = 0;
			}
			state.interval_trading_days++;
		} else if (strcmp(return_type, "yearly") == 0) {
			if (rec_year != state.current_year) {
				if (state.current_year != -1 &&
				    state.interval_trading_days > 0) {
					if (is_safe_denominator(
						    state.interval_start_price)) {
						double r =
							(state.prev_record
								 .close -
							 state.interval_start_price) /
							state.interval_start_price;
						printf("%04d,%.6f,%.2f,%.2f,%"
						       "d\n",
						       state.current_year, r,
						       state.interval_start_price,
						       state.prev_record.close,
						       state.interval_trading_days);
						total_periods_generated++;
					}
				}
				state.current_year = rec_year;
				state.interval_start_price = curr_record.close;
				state.interval_trading_days = 0;
			}
			state.interval_trading_days++;
		} else if (strcmp(return_type, "decade") == 0) {
			/* When transitioning into a new year, evaluate moving
			 * totals for the year that just ended */
			if (rec_year != state.current_year) {
				if (state.current_year != -1 &&
				    state.interval_trading_days > 0) {
					process_yearly_end_state(
						&state, state.current_year,
						state.prev_record.close,
						&total_periods_generated);
				}
				state.current_year = rec_year;
				state.interval_trading_days = 0;
			}
			state.interval_trading_days++;
		}

		state.prev_record = curr_record;
		state.has_prev_record = 1;
	}

	/* --- Wrap up trailing / leftover stream chunks at EOF --- */
	if (state.has_prev_record && state.interval_trading_days > 0) {
		if (strcmp(return_type, "monthly") == 0) {
			if (is_complete_month(state.current_year,
					      state.current_month,
					      state.prev_record.date.tm_mday)) {
				double r = (state.prev_record.close -
					    state.interval_start_price) /
					   state.interval_start_price;
				printf("%04d-%02d,%.6f,%.2f,%.2f,%d\n",
				       state.current_year, state.current_month,
				       r, state.interval_start_price,
				       state.prev_record.close,
				       state.interval_trading_days);
				total_periods_generated++;
			}
		} else if (strcmp(return_type, "yearly") == 0) {
			if (is_complete_year(state.prev_record.date.tm_mon + 1,
					     state.prev_record.date.tm_mday)) {
				double r = (state.prev_record.close -
					    state.interval_start_price) /
					   state.interval_start_price;
				printf("%04d,%.6f,%.2f,%.2f,%d\n",
				       state.current_year, r,
				       state.interval_start_price,
				       state.prev_record.close,
				       state.interval_trading_days);
				total_periods_generated++;
			}
		} else if (strcmp(return_type, "decade") == 0) {
			/* Process the final trailing year at EOF if it
			 * represents a complete year */
			if (is_complete_year(state.prev_record.date.tm_mon + 1,
					     state.prev_record.date.tm_mday)) {
				process_yearly_end_state(
					&state, state.current_year,
					state.prev_record.close,
					&total_periods_generated);
			}
		}
	}

	fprintf(stderr,
		"Processed %ld lines. Generated %ld interval records.\n",
		total_records, total_periods_generated);
	return 0;
}

int is_complete_month(int year, int month, int last_day)
{
	int days_in_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if (month == 2 &&
	    ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))) {
		days_in_month[1] = 29;
	}
	return last_day == days_in_month[month - 1];
}

int is_complete_year(int last_month, int last_day)
{
	return last_month == 12 && last_day == 31;
}

void print_usage(FILE *out, const char *program_name)
{
	fprintf(out, "Usage: %s -t return_type [-h] < input.csv\n\n",
		program_name);
	fprintf(out, "Reads the daily S&P 500 CSV from standard input.\n\n");
	fprintf(out, "Options:\n");
	fprintf(out, "  -t return_type Specify return type: daily, monthly, "
		     "yearly, or decade (moving 10y)\n");
	fprintf(out, "  -h             Show this help message\n\n");
}
