/*
 * Russian Roulette Simulation
 *
 * A Monte Carlo simulation of the deadly game of Russian Roulette,
 * exploring survival probabilities through statistical analysis.
 * Uses roll_dice() to simulate the chamber selection.
 */

#include "../../common/lib_generators.h"

#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/**
 * Play one trial: pull until the fatal chamber is hit
 * @return: Number of pulls survived before the fatal one
 *
 * The cylinder is re-spun before every pull, so each pull is
 * independent with a 1/6 chance of death.
 */
static long simulate_trial(void)
{
	long survived = 0;

	while (roll_dice() != 1)
		survived++;
	return survived;
}

/**
 * Print usage information
 */
static void print_usage(FILE *out, const char *prog_name)
{
	fprintf(out, "Usage: %s -t <number_of_trials>\n", prog_name);
	fprintf(out, "  -t trials    Number of simulation trials (must be "
		     "positive)\n");
	fprintf(out, "  -h           Show this help\n");
	fprintf(out, "\n");
	fprintf(out, "Each trial pulls the trigger, re-spinning every time, "
		     "until the player dies.\n");
	fprintf(out, "Writes CSV (trial,survived) to stdout.\n");
}

int main(int argc, char *argv[])
{
	int trials = 0;
	int opt;

	/* Parse command line arguments */
	while ((opt = getopt(argc, argv, "t:h")) != -1) {
		switch (opt) {
		case 't':
			trials = atoi(optarg);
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

	/* Validate input */
	if (trials <= 0) {
		fprintf(stderr,
			"Number of trials must be a positive integer.\n");
		print_usage(stderr, argv[0]);
		return 1;
	}

	/* Initialize random seed */
	srand(time(NULL));

	/* Run simulation, one CSV row per trial */
	printf("trial,survived\n");
	for (int trial = 0; trial < trials; trial++)
		printf("%d,%ld\n", trial + 1, simulate_trial());

	fprintf(stderr, "Total Trials: %d\n", trials);

	return 0;
}
