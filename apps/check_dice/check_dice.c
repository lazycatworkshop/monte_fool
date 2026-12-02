#include "../../common/lib_generators.h"

#include <getopt.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define DICE_SIDES 6
#define DEFAULT_ROLLS 1000

/* Global variables */
static int verbosity = 0;
static int num_rolls = DEFAULT_ROLLS;

/* Function pointer for dice rolling function */
static int (*dice_roll_func)(void) = roll_dice;

static void print_usage(FILE *out, const char *program_name)
{
	fprintf(out, "Usage: %s -r <number_of_rolls>\n", program_name);
	fprintf(out, "Options:\n");
	fprintf(out,
		"  -r <number_of_rolls>  Number of dice rolls to simulate "
		"(default: %d)\n",
		DEFAULT_ROLLS);
	fprintf(out, "  -t                    Use True Random Number Generator "
		     "(TRNG)\n");
	fprintf(out, "  -v                    Increase verbosity level (can be "
		     "used multiple times)\n");
	fprintf(out, "  -h                    Show this help message\n");
	fprintf(out, "\nWrites CSV (side,count,percentage) to stdout; "
		     "diagnostics go to stderr.\n");
}

/**
 * simulate_dice_rolls - Run dice simulation and write the counts as CSV
 *
 * Performs the main dice rolling simulation using the global num_rolls value.
 * Initializes random seed, performs the specified number of rolls, tracks
 * frequency of each side, and writes side,count,percentage rows to stdout.
 * Everything else goes to stderr so stdout stays pipeable.
 *
 * If verbosity >= 1, also performs fairness analysis including RMS deviation
 * calculation and fairness assessment. If verbosity >= 2, shows individual
 * roll results and side deviations.
 *
 * Uses global variables: num_rolls, verbosity
 */
static void simulate_dice_rolls(void)
{
	int counts[DICE_SIDES + 1] = {0};
	int roll;

	/* Initialize random seed */
	srand(time(NULL));

	if (verbosity >= 1) {
		fprintf(stderr, "Starting simulation of %d dice rolls...\n",
			num_rolls);
		if (dice_roll_func == roll_dice) {
			fprintf(stderr, "Using Pseudo Random Number Generator "
					"(PRNG)\n");
		} else {
			fprintf(stderr, "Using True Random Number Generator "
					"(TRNG)\n");
		}
	}

	/* Perform the rolls */
	for (int i = 0; i < num_rolls; i++) {
		roll = dice_roll_func();
		counts[roll]++;

		if (verbosity >= 2) {
			fprintf(stderr, "Roll %d: %d\n", i + 1, roll);
		}
	}

	fprintf(stderr, "Dice Roll Results for %d rolls of a %d-sided dice:\n",
		num_rolls, DICE_SIDES);

	printf("side,count,percentage\n");
	for (int i = 1; i <= DICE_SIDES; i++) {
		double percentage = (double)counts[i] / num_rolls * 100.0;
		printf("%d,%d,%.2f\n", i, counts[i], percentage);
	}

	if (verbosity >= 1) {
		fprintf(stderr, "\nFairness Analysis:\n");
		double expected_percentage = 100.0 / DICE_SIDES;
		fprintf(stderr, "Expected percentage per side: %.2f%%\n",
			expected_percentage);

		double total_deviation = 0.0;
		for (int i = 1; i <= DICE_SIDES; i++) {
			double percentage =
				(double)counts[i] / num_rolls * 100.0;
			double deviation = percentage - expected_percentage;
			total_deviation += deviation * deviation;
			if (verbosity >= 2) {
				fprintf(stderr, "Side %d deviation: %.2f%%\n",
					i, deviation);
			}
		}

		double rms_deviation = sqrt(total_deviation / DICE_SIDES);
		fprintf(stderr, "RMS deviation from expected: %.2f%%\n",
			rms_deviation);

		if (rms_deviation < 2.0) {
			fprintf(stderr,
				"Dice appears to be fair (low deviation)\n");
		} else if (rms_deviation < 5.0) {
			fprintf(stderr, "Dice shows moderate deviation from "
					"fairness\n");
		} else {
			fprintf(stderr, "Dice shows significant deviation from "
					"fairness\n");
		}
	}
}

int main(int argc, char *argv[])
{
	int opt;

	/* Parse command line arguments */
	while ((opt = getopt(argc, argv, "r:tvh")) != -1) {
		switch (opt) {
		case 'r':
			num_rolls = atoi(optarg);
			if (num_rolls <= 0) {
				fprintf(stderr, "Error: Number of rolls must "
						"be a positive integer\n");
				return EXIT_FAILURE;
			}
			break;
		case 't':
			dice_roll_func = roll_dice_trng;
			break;
		case 'v':
			verbosity++;
			break;
		case 'h':
			print_usage(stdout, argv[0]);
			return EXIT_SUCCESS;
		default:
			print_usage(stderr, argv[0]);
			return EXIT_FAILURE;
		}
	}

	/* Check for extra arguments */
	if (optind < argc) {
		fprintf(stderr, "Error: Unexpected arguments\n");
		print_usage(stderr, argv[0]);
		return EXIT_FAILURE;
	}

	/* Run the simulation */
	simulate_dice_rolls();

	return EXIT_SUCCESS;
}
