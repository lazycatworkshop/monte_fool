/* moving_totals.c - Compute a moving window total of a CSV column.
 *
 * It takes input data from stdin, processes it line-by-line using a circular
 * buffer for O(p) memory usage where 'p' is the window period.
 *
 * Usage: ./moving_totals -c column_name -p period [-n new_column_name] <
 * input.csv
 */

#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_usage(const char *program_name)
{
	printf("Usage: %s -c data_column -p period [-n new_column_name]\n",
	       program_name);
	printf("  -c data_column      Specify the data column to accumulate "
	       "(e.g., 'return')\n");
	printf("  -p period           The window size/period for the rolling "
	       "total (integer > 0)\n");
	printf("  -n new_column_name  Optional name for the new column "
	       "(default: 'moving_total')\n");
	printf("  -h                  Show this help message\n");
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

int main(int argc, char *argv[])
{
	const char *data_column = NULL;
	const char *new_col_name = "moving_total";
	int period = 0;
	int opt;

	/* Parse command line options */
	while ((opt = getopt(argc, argv, "c:p:n:h")) != -1) {
		switch (opt) {
		case 'c':
			data_column = optarg;
			break;
		case 'p':
			period = atoi(optarg);
			break;
		case 'n':
			new_col_name = optarg;
			break;
		case 'h':
			print_usage(argv[0]);
			return 0;
		default:
			print_usage(argv[0]);
			return 1;
		}
	}

	if (optind < argc) {
		fprintf(stderr, "%s: unexpected operand '%s'\n", argv[0],
			argv[optind]);
		print_usage(argv[0]);
		return 1;
	}

	if (data_column == NULL || period <= 0) {
		fprintf(stderr, "Error: Data column (-c) and a positive Period "
				"(-p) are required\n");
		print_usage(argv[0]);
		return 1;
	}

	/* Set up circular buffer for tracking the moving window */
	double *buffer = calloc(period, sizeof(double));
	if (buffer == NULL) {
		fprintf(stderr,
			"Error: Failed to allocate memory for period buffer\n");
		return 1;
	}
	int buffer_index = 0;
	int count = 0; /* Tracks total rows processed to handle incomplete
			  windows */
	double running_window_sum = 0.0;

	char line[4096];
	char line_copy[4096];
	char *lp = line_copy;

	/* Read header line */
	if (fgets(line, sizeof(line), stdin) == NULL) {
		fprintf(stderr, "Error: No input data\n");
		free(buffer);
		return 1;
	}

	line[strcspn(line, "\r\n")] = '\0';
	strcpy(line_copy, line);

	/* Parse header to find column index */
	char *token;
	int column_index = -1;
	int current_index = 0;

	token = safe_strsep(&lp, ",");
	while (token != NULL) {
		if (strcmp(token, data_column) == 0) {
			column_index = current_index;
			break;
		}
		current_index++;
		token = safe_strsep(&lp, ",");
	}

	if (column_index == -1) {
		fprintf(stderr, "Error: Data column '%s' not found in header\n",
			data_column);
		free(buffer);
		return 1;
	}

	/* Print the new header row */
	printf("%s,%s\n", line, new_col_name);

	/* Read and process data lines incrementally */
	while (fgets(line, sizeof(line), stdin) != NULL) {
		line[strcspn(line, "\r\n")] = '\0';
		strcpy(line_copy, line);

		int col_idx = 0;
		double new_value = 0.0;
		int found = 0;

		lp = line_copy;
		token = safe_strsep(&lp, ",");
		while (token != NULL) {
			if (col_idx == column_index) {
				new_value = atof(token);
				found = 1;
				break;
			}
			col_idx++;
			token = safe_strsep(&lp, ",");
		}

		if (found) {
			/* Subtract the oldest value leaving the window */
			double old_value = buffer[buffer_index];
			running_window_sum -= old_value;

			/* Add the new value to the window and store it in the
			 * buffer */
			running_window_sum += new_value;
			buffer[buffer_index] = new_value;

			/* Advance the circular buffer head */
			buffer_index = (buffer_index + 1) % period;
			count++;
		}

		/* Handle initial period output structure */
		if (count < period) {
			/* Skip the N/A cases */
		} else {
			printf("%s,%f\n", line, running_window_sum);
		}
	}

	free(buffer);
	return 0;
}
