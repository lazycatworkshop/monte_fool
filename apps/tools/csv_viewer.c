/* csv_viewer.c - Display CSV data from stdin as a table.
 *
 * Input is processed one line at a time using fixed-size buffers, so column
 * widths cannot depend on the data: every column has the same width (-w) and
 * longer cells are truncated. The first line is the header and defines the
 * number of columns. Numeric cells are right-aligned, others left-aligned.
 * Quoted fields may contain delimiters and doubled quotes, but not newlines.
 *
 * Usage: ./csv_viewer [-d delimiter] [-w column_width] < input.csv
 */

#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_SIZE 4096
#define MAX_COLS 64
#define DEFAULT_WIDTH 16
#define MIN_WIDTH 4

static void print_usage(const char *program_name)
{
	printf("Usage: %s [-d delimiter] [-w column_width] < input.csv\n",
	       program_name);
	printf("  -d delimiter     Field delimiter character (default: ',')\n");
	printf("  -w column_width  Width of every column, longer cells are "
	       "truncated (minimum %d, default: %d)\n",
	       MIN_WIDTH, DEFAULT_WIDTH);
	printf("  -h               Show this help message\n");
}

/* Number of UTF-8 code points in s. */
static size_t u8len(const char *s)
{
	size_t n = 0;

	for (; *s; s++)
		if (((unsigned char)*s & 0xC0) != 0x80)
			n++;
	return n;
}

/* Print the first n UTF-8 code points of s. */
static void put_chars(const char *s, size_t n)
{
	const char *p = s;

	while (n > 0 && *p) {
		p++;
		while (((unsigned char)*p & 0xC0) == 0x80)
			p++;
		n--;
	}
	fwrite(s, 1, (size_t)(p - s), stdout);
}

static void put_spaces(size_t n)
{
	while (n-- > 0)
		putchar(' ');
}

/* Split line in place into at most max fields; returns the field count. */
static size_t split_line(char *line, char delim, char **fields, size_t max)
{
	char *r = line;
	char *w = line;
	size_t n = 0;

	for (;;) {
		char *start = w;
		int in_quotes = 0;

		fields[n++] = start;
		for (; *r; r++) {
			if (in_quotes) {
				if (*r != '"')
					*w++ = *r;
				else if (r[1] == '"')
					*w++ = *r++;
				else
					in_quotes = 0;
			} else if (*r == '"' && w == start) {
				in_quotes = 1;
			} else if (*r == delim) {
				break;
			} else {
				*w++ = *r;
			}
		}
		int at_end = (*r == '\0');

		*w++ = '\0';
		if (at_end || n == max)
			break;
		r++;
	}
	return n;
}

static int is_number(const char *s)
{
	char *end;

	strtod(s, &end);
	return end != s && *end == '\0';
}

static void print_rule(size_t ncols, size_t width)
{
	for (size_t j = 0; j < ncols; j++) {
		putchar('+');
		for (size_t k = 0; k < width + 2; k++)
			putchar('-');
	}
	puts("+");
}

static void print_cell(const char *s, size_t width, int right)
{
	size_t len = u8len(s);
	int truncate = len > width;
	size_t shown = truncate ? width : len;

	if (right)
		put_spaces(width - shown);
	if (truncate) {
		put_chars(s, width - 3);
		fputs("...", stdout);
	} else {
		fputs(s, stdout);
	}
	if (!right)
		put_spaces(width - shown);
}

static void print_row(char **fields, size_t nfields, size_t ncols, size_t width,
		      int align_numbers)
{
	for (size_t j = 0; j < ncols; j++) {
		const char *s = j < nfields ? fields[j] : "";
		int right = align_numbers && s[0] != '\0' && is_number(s);

		fputs("| ", stdout);
		print_cell(s, width, right);
		putchar(' ');
	}
	puts("|");
}

int main(int argc, char *argv[])
{
	char delim = ',';
	size_t width = DEFAULT_WIDTH;
	int opt;

	while ((opt = getopt(argc, argv, "d:w:h")) != -1) {
		switch (opt) {
		case 'd':
			if (optarg[0] == '\0' || optarg[1] != '\0') {
				fprintf(stderr, "Error: delimiter must be a "
						"single character\n");
				return 1;
			}
			delim = optarg[0];
			break;
		case 'w': {
			char *end;
			long w = strtol(optarg, &end, 10);

			if (*optarg == '\0' || *end != '\0' || w < MIN_WIDTH) {
				fprintf(stderr,
					"Error: column_width must be an "
					"integer >= %d\n",
					MIN_WIDTH);
				return 1;
			}
			width = (size_t)w;
			break;
		}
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

	char line[LINE_SIZE];
	char *fields[MAX_COLS];
	size_t ncols = 0;
	size_t data_rows = 0;
	unsigned long lineno = 0;

	while (fgets(line, sizeof(line), stdin) != NULL) {
		size_t len = strcspn(line, "\r\n");

		lineno++;
		if (line[len] == '\0' && !feof(stdin)) {
			fprintf(stderr, "Error: line %lu exceeds %d bytes\n",
				lineno, LINE_SIZE - 1);
			return 1;
		}
		line[len] = '\0';
		if (len == 0)
			continue;

		size_t nfields = split_line(line, delim, fields, MAX_COLS);

		if (ncols == 0) {
			ncols = nfields;
			print_rule(ncols, width);
			print_row(fields, nfields, ncols, width, 0);
			print_rule(ncols, width);
		} else {
			print_row(fields, nfields, ncols, width, 1);
			data_rows++;
		}
	}

	if (ncols == 0) {
		fprintf(stderr, "Error: No input data\n");
		return 1;
	}

	if (data_rows > 0)
		print_rule(ncols, width);
	printf("%zu row%s\n", data_rows, data_rows == 1 ? "" : "s");
	return 0;
}
