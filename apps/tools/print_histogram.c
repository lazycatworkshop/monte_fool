/* print_histogram.c - Draw histogram
 *
 * This program reads numerical data from standard input and prints a histogram
 * to standard output. The input data is expected to be in CSV format and to
 * have a header line with column names. The user can specify the number of
 * bins for the histogram via command line options.
 *
 * Usage: print_histogram -c column -b num_bins
 *
 */

#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_usage(const char *program_name)
{
	printf("Usage: %s -c data_column -b num_bins\n", program_name);
	printf("  -c data_column  Specify the data column to analyze (e.g., "
	       "'value')\n");
	printf("  -b num_bins     Specify the number of bins for the "
	       "histogram\n");
	printf("  -h              Show this help message\n");
}

int main(int argc, char *argv[])
{
	const char *data_column = NULL;
	int num_bins = 10; /* Default number of bins */
	int opt;

	/* Parse command line options */
	while ((opt = getopt(argc, argv, "c:b:h")) != -1) {
		switch (opt) {
		case 'c':
			data_column = optarg;
			break;
		case 'b':
			num_bins = atoi(optarg);
			if (num_bins <= 0) {
				fprintf(stderr, "Error: Number of bins must be "
						"positive\n");
				return 1;
			}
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

	/* Read data from stdin and build histogram */
	char line[256];
	int *histogram = calloc(num_bins, sizeof(int));
	if (histogram == NULL) {
		fprintf(stderr, "Error: Memory allocation failed\n");
		return 1;
	}

	/* Read header line */
	if (fgets(line, sizeof(line), stdin) == NULL) {
		fprintf(stderr, "Error: No input data\n");
		free(histogram);
		return 1;
	}

	/* Parse header to find column index */
	char *token;
	int column_index = -1;
	int index = 0;

	/* Remove newline from header line if present */
	char *newline = strchr(line, '\n');
	if (newline) {
		*newline = '\0';
	}

	token = strtok(line, ",");
	while (token != NULL) {
		if (strcmp(token, data_column) == 0) {
			column_index = index;
			break;
		}
		token = strtok(NULL, ",");
		index++;
	}

	if (column_index == -1) {
		fprintf(stderr,
			"Error: Specified column '%s' not found in header\n",
			data_column);
		free(histogram);
		return 1;
	}

	/* Read data lines and populate the data array */
	size_t data_capacity = 1000;
	double *data =
		malloc(data_capacity * sizeof(double)); /* Initial size */
	if (data == NULL) {
		fprintf(stderr, "Error: Memory allocation failed\n");
		free(histogram);
		return EXIT_FAILURE;
	}
	size_t data_count = 0;
	double value;
	double min_value = __DBL_MAX__;
	double max_value = -__DBL_MAX__;
	while (fgets(line, sizeof(line), stdin) != NULL) {
		token = strtok(line, ",");
		index = 0;
		while (token != NULL) {
			if (index == column_index) {
				value = atof(token);
				data[data_count++] = value;
				/* Resize data array if needed */
				if (data_count >= data_capacity) {
					data_capacity *= 2;
					double *new_data = realloc(
						data,
						data_capacity * sizeof(double));
					if (new_data == NULL) {
						fprintf(stderr,
							"Error: Memory "
							"allocation failed\n");
						free(data);
						free(histogram);
						return EXIT_FAILURE;
					}
					data = new_data;
				}
				if (value < min_value)
					min_value = value;
				if (value > max_value)
					max_value = value;
				break;
			}
			token = strtok(NULL, ",");
			index++;
		}
	}

	/* Calculate bin width */
	double bin_width = (max_value - min_value) / num_bins;
	if (bin_width == 0)
		bin_width = 1; /* Avoid division by zero */

	/* Populate histogram */
	int max_count = 0;
	for (size_t i = 0; i < data_count; i++) {
		int bin_index = (int)((data[i] - min_value) / bin_width);
		if (bin_index == num_bins)
			bin_index--; /* Include max value in last bin */
		histogram[bin_index]++;
		if (histogram[bin_index] > max_count)
			max_count = histogram[bin_index];
	}

	/* Print histogram */
	printf("Histogram for column '%s':\n", data_column);
	const int bar_max_width = 60; /* # of characters for histogram bar */
	for (int i = 0; i < num_bins; i++) {
		double bin_start = min_value + i * bin_width;
		double bin_end = bin_start + bin_width;
		printf("[%7.4f - %7.4f): ", bin_start, bin_end);
		int bar_length =
			(int)(histogram[i] / (double)max_count * bar_max_width);
		if (bar_length > bar_max_width)
			bar_length = bar_max_width;
		for (int j = 0; j < bar_length; j++) {
			printf("*");
		}
		if (histogram[i] > 0)
			printf(" (%d)\n", histogram[i]);
		else
			printf("\n");
	}
	free(histogram);
	return EXIT_SUCCESS;
}
