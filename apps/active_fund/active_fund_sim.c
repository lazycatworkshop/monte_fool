/* active_fund_sim.c - Active Fund Simulation to demonstrate the phenomenon
 * of regression to the mean. The alpha returns, abnormal unexpected return
 * is the sum sum of skill and luck. The assumption is that skill and luck are
 * normally distributed random variables.
 *
 * The program takes in the following command line arguments:
 * -m skill_mean: Mean of the skill distribution
 * -s skill_stddev: Standard deviation of the skill distribution
 * -l luck_mean: Mean of the luck distribution
 * -L luck_stddev: Standard deviation of the luck distribution
 *
 * It will simulate a number of funds over a number of years. It records
 * the top half funds in the first year and tracks their performance over the
 * subsequent years for which it prints the number of funds that remain in the
 * top half.
 *
 * The year,remaining_funds table is written as CSV to stdout; the simulation
 * parameters go to stderr so the table can be piped to other programs.
 */

#include "../../common/lib_generators.h"

#include <getopt.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define DEFAULT_NUM_FUNDS 1010
#define TOP_HALF_SIZE (DEFAULT_NUM_FUNDS / 2)
#define DEFAULT_NUM_YEARS 5

#define DEFAULT_SKILL_MEAN 0.0
#define DEFAULT_SKILL_STDDEV 0.0125
#define DEFAULT_LUCK_MEAN 0.0
#define DEFAULT_LUCK_STDDEV 0.1

struct fund_record {
	int id;
	double skill;
	double current_perf;
	int is_eliminated;
};

static void print_usage(const char *prog_name)
{
	fprintf(stderr,
		"Usage: %s [-m skill_mean] "
		"[-s skill_stddev] [-l luck_mean] [-L luck_stddev]\n",
		prog_name);
}

static int compare_funds(const void *a, const void *b)
{
	const struct fund_record *fund_a = (const struct fund_record *)a;
	const struct fund_record *fund_b = (const struct fund_record *)b;

	if (fund_a->current_perf < fund_b->current_perf)
		return 1;
	if (fund_a->current_perf > fund_b->current_perf)
		return -1;
	return 0;
}

int main(int argc, char *argv[])
{
	int opt;
	int num_years = DEFAULT_NUM_YEARS;
	double skill_mean = DEFAULT_SKILL_MEAN;
	double skill_stddev = DEFAULT_SKILL_STDDEV;
	double luck_mean = DEFAULT_LUCK_MEAN;
	double luck_stddev = DEFAULT_LUCK_STDDEV;

	while ((opt = getopt(argc, argv, "m:s:l:L:h")) != -1) {
		switch (opt) {
		case 'm':
			skill_mean = atof(optarg);
			break;
		case 's':
			skill_stddev = atof(optarg);
			break;
		case 'l':
			luck_mean = atof(optarg);
			break;
		case 'L':
			luck_stddev = atof(optarg);
			break;
		case 'h':
			print_usage(argv[0]);
			return EXIT_SUCCESS;
		default:
			print_usage(argv[0]);
			return EXIT_FAILURE;
		}
	}

	if (optind < argc) {
		fprintf(stderr, "%s: unexpected operand '%s'\n", argv[0],
			argv[optind]);
		print_usage(argv[0]);
		return EXIT_FAILURE;
	}

	/* Parameters go to stderr; stdout carries only CSV */
	fprintf(stderr, "Simulation Parameters:\n");
	fprintf(stderr, "Number of Funds: %d\n", DEFAULT_NUM_FUNDS);
	fprintf(stderr, "Number of Years: %d\n", num_years);
	fprintf(stderr, "Skill Mean: %f\n", skill_mean);
	fprintf(stderr, "Skill Std Dev: %f\n", skill_stddev);
	fprintf(stderr, "Luck Mean: %f\n", luck_mean);
	fprintf(stderr, "Luck Std Dev: %f\n", luck_stddev);

	printf("year,remaining_funds\n");

	/* Initialize funds */
	struct fund_record funds[DEFAULT_NUM_FUNDS];
	for (int i = 0; i < DEFAULT_NUM_FUNDS; i++) {
		funds[i].id = i;
		funds[i].skill = get_normal(skill_mean, skill_stddev);
		funds[i].current_perf = 0.0;
		funds[i].is_eliminated = 0;
	}

	/* Simulate the funds over the specified number of years */
	for (int year = 0; year < num_years; year++) {
		/* Update fund performances */
		for (int i = 0; i < DEFAULT_NUM_FUNDS; i++) {
			funds[i].current_perf =
				funds[i].skill +
				get_normal(luck_mean, luck_stddev);
		}

		/* Sort funds by performance */
		qsort(funds, DEFAULT_NUM_FUNDS, sizeof(struct fund_record),
		      compare_funds);

		/* Eliminate bottom half */
		for (int i = TOP_HALF_SIZE; i < DEFAULT_NUM_FUNDS; i++) {
			funds[i].is_eliminated = 1;
		}

		/* Count the remaining funds */
		int remaining_funds = 0;
		for (int i = 0; i < DEFAULT_NUM_FUNDS; i++) {
			if (!funds[i].is_eliminated) {
				remaining_funds++;
			}
		}
		printf("%d,%d\n", year + 1, remaining_funds);
	}

	return EXIT_SUCCESS;
}
