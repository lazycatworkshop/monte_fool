#include "../../common/lib_generators.h"

#include <errno.h>
#include <fcntl.h>
#include <getopt.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

/* Default simulation parameters */
#define DEFAULT_SIMULATIONS 10000
#define DEFAULT_MEAN_RETURN 15.0
#define DEFAULT_VOLATILITY 10.0

/**
 * Generate a return for a given time period
 * @mean_annual: Mean annual return (as percentage)
 * @vol_annual: Annual volatility (as percentage)
 * @time_fraction: Fraction of year (1.0 = 1 year, 1/12 = 1 month, etc.)
 */
static double generate_return(double mean_annual, double vol_annual,
			      double time_fraction)
{
	double mean_period = mean_annual * time_fraction / 100.0;
	double vol_period = vol_annual * sqrt(time_fraction) / 100.0;

	/* All RNG tracking and math transforms are cleanly abstracted here */
	return get_normal(mean_period, vol_period);
}

/**
 * Calculate probability of positive return for a given time period
 */
static double calc_positive_prob(double mean_annual, double vol_annual,
				 double time_fraction, int n_sims)
{
	int positive_count = 0;

	for (int i = 0; i < n_sims; i++) {
		double ret =
			generate_return(mean_annual, vol_annual, time_fraction);
		if (ret > 0.0) {
			positive_count++;
		}
	}

	return (double)positive_count / n_sims * 100.0;
}

/**
 * Calculate noise-to-signal ratio for a given time period
 */
static double calc_noise_to_signal(double mean_annual, double vol_annual,
				   double time_fraction)
{
	double mean_period = mean_annual * time_fraction / 100.0;
	double vol_period = vol_annual * sqrt(time_fraction) / 100.0;

	if (mean_period == 0.0) {
		return INFINITY;
	}

	return vol_period / mean_period;
}

/**
 * Calculate probability within one standard deviation
 */
static void calc_one_sigma_prob(double mean_annual, double vol_annual,
				int n_sims, double *lower_bound,
				double *upper_bound, double *probability)
{
	*lower_bound = mean_annual - vol_annual;
	*upper_bound = mean_annual + vol_annual;

	int within_count = 0;

	for (int i = 0; i < n_sims; i++) {
		double ret = generate_return(mean_annual, vol_annual, 1.0) *
			     100.0; /* Convert to percentage */
		if (ret >= *lower_bound && ret <= *upper_bound) {
			within_count++;
		}
	}

	*probability = (double)within_count / n_sims * 100.0;
}

static void print_usage(FILE *out, const char *prog_name)
{
	fprintf(out,
		"Usage: %s [-n simulations] [-m mean_return] [-v volatility] "
		"[-t] [-u]\n",
		prog_name);
	fprintf(out,
		"  -n simulations   Number of Monte Carlo simulations "
		"(default: "
		"%d)\n",
		DEFAULT_SIMULATIONS);
	fprintf(out,
		"  -m mean_return   Mean annual return as percent (default: "
		"%.1f)\n",
		DEFAULT_MEAN_RETURN);
	fprintf(out,
		"  -v volatility    Annual volatility as percent (default: "
		"%.1f)\n",
		DEFAULT_VOLATILITY);
	fprintf(out, "  -t               Test mode: force PRNG fallback\n");
	fprintf(out, "  -u               Show user/permission information\n");
	fprintf(out, "\n");
	fprintf(out,
		"Writes CSV (scale,positive_return_pct,noise_to_signal) to "
		"stdout; parameters and the one-sigma summary go to "
		"stderr.\n");
	fprintf(out, "\n");
	fprintf(out, "Random Number Generator Priority:\n");
	fprintf(out, "  1. /dev/hwrng    - Hardware TRNG (true randomness)\n");
	fprintf(out, "  2. /dev/urandom  - Cryptographically secure PRNG\n");
	fprintf(out, "  3. rand()        - Standard PRNG fallback\n");
	fprintf(out, "\n");
	fprintf(out, "For detailed RNG information, use: rng_info\n");
}

/**
 * Show user and permission information
 */
static void show_user_info_func(void)
{
	printf("User and Permission Information:\n");
	printf("===============================\n\n");

	printf("Current User ID (UID): %d\n", getuid());
	printf("Effective User ID (EUID): %d\n", geteuid());
	printf("Current Group ID (GID): %d\n", getgid());
	printf("Effective Group ID (EGID): %d\n", getegid());

	if (geteuid() == 0) {
		printf("Status: Running as root (can access /dev/hwrng)\n");
	} else {
		printf("Status: Running as regular user (cannot access "
		       "/dev/hwrng)\n");
		printf("Suggestion: Use 'sudo %s [options]' to access hardware "
		       "RNG\n",
		       getenv("_") ? getenv("_") : "monte_dentist");
	}
	printf("\n");

	printf("Hardware RNG Access Test:\n");
	int hwrng_fd = open("/dev/hwrng", O_RDONLY | O_NONBLOCK);
	if (hwrng_fd >= 0) {
		printf("✓ /dev/hwrng is accessible\n");
		close(hwrng_fd);
	} else {
		printf("✗ /dev/hwrng is not accessible: %s\n", strerror(errno));
	}
	printf("\n");
}

int main(int argc, char *argv[])
{
	int n_simulations = DEFAULT_SIMULATIONS;
	double mean_return = DEFAULT_MEAN_RETURN;
	double volatility = DEFAULT_VOLATILITY;
	int show_user_info = 0;
	int opt;

	/* Parse command line arguments */
	while ((opt = getopt(argc, argv, "n:m:v:htu")) != -1) {
		switch (opt) {
		case 'n':
			n_simulations = atoi(optarg);
			if (n_simulations <= 0) {
				fprintf(stderr, "Error: Number of simulations "
						"must be positive\n");
				return 1;
			}
			break;
		case 'm':
			mean_return = atof(optarg);
			break;
		case 'v':
			volatility = atof(optarg);
			if (volatility < 0) {
				fprintf(stderr, "Error: Volatility must be "
						"non-negative\n");
				return 1;
			}
			break;
		case 't':
			set_prng_fallback(1);
			fprintf(stderr,
				"Test mode enabled: forcing PRNG fallback\n");
			break;
		case 'u':
			show_user_info = 1;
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

	/* Show user information if requested */
	if (show_user_info) {
		show_user_info_func();
		return 0;
	}

	/* Initialize random seed */
	srand(time(NULL));

	/* Parameters and the one-sigma summary go to stderr; stdout is CSV */
	fprintf(stderr, "Monte Carlo Simulation of Dentist's Investments\n");
	fprintf(stderr, "Annual expected return\t: %.0f%%\n", mean_return);
	fprintf(stderr, "Annual volatility\t: %.0f%%\n", volatility);
	fprintf(stderr, "Number of paths\t\t: %d\n", n_simulations);
	fprintf(stderr, "\n");

	double lower_bound, upper_bound, one_sigma_prob;
	calc_one_sigma_prob(mean_return, volatility, n_simulations,
			    &lower_bound, &upper_bound, &one_sigma_prob);

	fprintf(stderr,
		"Probability of return within one standard deviation:\n");
	fprintf(stderr, "Lower bound: %.2f%%\n", lower_bound);
	fprintf(stderr, "Upper bound: %.2f%%\n", upper_bound);
	fprintf(stderr, "Probability: %.2f%%\n", one_sigma_prob);

	static const struct {
		const char *label;
		double time_fraction;
	} time_scales[] = {
		{"1 year", 1.0},
		{"1 month", 1.0 / 12.0},
		{"1 day", 1.0 / (12.0 * 21.0)},
		{"1 hour", 1.0 / (12.0 * 21.0 * 8.0)},
		{"1 minute", 1.0 / (12.0 * 21.0 * 8.0 * 60.0)},
		{"1 second", 1.0 / (12.0 * 21.0 * 8.0 * 60.0 * 60.0)}};

	printf("scale,positive_return_pct,noise_to_signal\n");
	for (size_t i = 0; i < sizeof(time_scales) / sizeof(time_scales[0]);
	     i++) {
		double prob = calc_positive_prob(mean_return, volatility,
						 time_scales[i].time_fraction,
						 n_simulations);
		double ratio = calc_noise_to_signal(
			mean_return, volatility, time_scales[i].time_fraction);
		printf("%s,%.2f,%.2f\n", time_scales[i].label, prob, ratio);
	}

	return 0;
}
