/* get_stats.c - Calculate the max, min, mean, stddev, and median from a
 * dataset.
 *
 * It takes input data from stdin and commandline arguments for the title of the
 * data column and type of stddev: population or sample.
 *
 * Uses Welford's algorithm for incremental computation, allowing it to process
 * arbitrarily large datasets with constant memory usage (O(1) space
 * complexity).
 *
 * The input file has a format as follows:
 *
 * period,return,start_price,end_price,trading_days
 * 1927,0.000000,17.66,17.66,1
 * 1928,0.371059,17.76,24.35,250
 * 1929,-0.135429,24.81,21.45,249
 *
 */

#include "../../common/lib_stats.h"

#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_usage(const char *program_name)
{
	printf("Usage: %s -c data_column -s stddev_type\n", program_name);
	printf("  -c data_column  Specify the data column to analyze (e.g., "
	       "'return')\n");
	printf("  -s stddev_type  Specify 'population' or 'sample'(default) "
	       "for standard deviation calculation\n");
	printf("  -h              Show this help message\n");
}

/* Comparison function for qsort to calculate the median */
static int compare_doubles(const void *a, const void *b)
{
	double da = *(const double *)a;
	double db = *(const double *)b;
	return (da > db) - (da < db);
}

/* Function to sort data and compute the median */
static double get_median(double *data, size_t count)
{
	if (count == 0) {
		return 0.0;
	}

	qsort(data, count, sizeof(double), compare_doubles);

	if (count % 2 == 1) {
		return data[count / 2];
	} else {
		return (data[(count / 2) - 1] + data[count / 2]) / 2.0;
	}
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
	const char *stddev_type = NULL;
	int opt;
	/* Parse command line options */
	while ((opt = getopt(argc, argv, "c:s:h")) != -1) {
		switch (opt) {
		case 'c':
			data_column = optarg;
			break;
		case 's':
			stddev_type = optarg;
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

	if (data_column == NULL) {
		fprintf(stderr, "Error: Data column (-c) is required\n");
		print_usage(argv[0]);
		return 1;
	}

	/* Read data from stdin using streaming statistics */
	char line[256];
	char *lp = line;
	struct streaming_stats stream;
	init_streaming_stats(&stream);

	/* Variables for tracking median data */
	double *median_data = NULL;
	size_t median_capacity = 0;
	size_t median_count = 0;

	/* Read header line */
	if (fgets(line, sizeof(line), stdin) == NULL) {
		fprintf(stderr, "Error: No input data\n");
		return 1;
	}
	/* Parse header to find column index */
	char *token;
	int column_index = -1;
	int current_index = 0;

	/* Remove newline from header line if present */
	char *newline = strchr(line, '\n');
	if (newline) {
		*newline = '\0';
	}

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
		return 1;
	}

	/* Read and process data lines incrementally */
	while (fgets(line, sizeof(line), stdin) != NULL) {
		/* Parse line to extract the desired column */
		int col_idx = 0;
		lp = line;
		token = safe_strsep(&lp, ",");
		while (token != NULL) {
			if (col_idx == column_index) {
				/* Convert to double and update streaming
				 * statistics */
				double value = atof(token);
				update_streaming_stats(&stream, value);

				/* Dynamic array expansion to store data for
				 * median calculation */
				if (median_count >= median_capacity) {
					median_capacity =
						median_capacity == 0
							? 128
							: median_capacity * 2;
					double *temp =
						realloc(median_data,
							median_capacity *
								sizeof(double));
					if (temp == NULL) {
						fprintf(stderr,
							"Error: Memory "
							"allocation failed for "
							"median data\n");
						free(median_data);
						return 1;
					}
					median_data = temp;
				}
				median_data[median_count++] = value;
				break;
			}
			col_idx++;
			token = safe_strsep(&lp, ",");
		}
	}

	/* Finalize statistics */
	struct statistics stats;
	int use_sample = 1; /* Default to sample standard deviation */
	if (stddev_type != NULL && strcmp(stddev_type, "population") == 0) {
		use_sample = 0;
	}

	finalize_streaming_stats(&stream, use_sample, &stats);

	/* Calculate Median */
	double median = get_median(median_data, median_count);

	printf("Max: %f\n", stats.max);
	printf("Min: %f\n", stats.min);
	printf("Mean: %f\n", stats.mean);
	printf("Standard Deviation: %f\n", stats.stddev);
	if (median_count > 0) {
		printf("Median: %f\n", median);
	} else {
		printf("Median: N/A (No data)\n");
	}

	if (median_count > 0) {
		double lower_bound = stats.mean - stats.stddev;
		double upper_bound = stats.mean + stats.stddev;
		size_t within_sigma_count = 0;

		/* Count how many values fall within [mean - stddev, mean +
		 * stddev] */
		for (size_t i = 0; i < median_count; i++) {
			if (median_data[i] >= lower_bound &&
			    median_data[i] <= upper_bound) {
				within_sigma_count++;
			}
		}

		double probability = (double)within_sigma_count / median_count;

		/* Print the requested bounds and empirical probability */
		printf("Lower Bound (1 Sigma): %f\n", lower_bound);
		printf("Upper Bound (1 Sigma): %f\n", upper_bound);
		printf("Probability within 1 Sigma: %f (%.2f%%)\n", probability,
		       probability * 100.0);
	} else {
		printf("1 Sigma Bounds/Probability: N/A (No data)\n");
	}

	/* Clean up dynamic memory allocation */
	free(median_data);

	return 0;
}
