/*
 * RNG Information Utility
 *
 * A dedicated utility for showing information about Random Number Generator
 * sources available on the system. Originally part of monte_dentist.c,
 * this has been separated into its own program for better modularity.
 */

#include "../../common/lib_generators.h"

#include <errno.h>
#include <fcntl.h>
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/**
 * Show information about available RNG sources
 */
static void show_rng_info_func(void)
{
	printf("Random Number Generator Information:\n");
	printf("====================================\n\n");

	/* Check /dev/hwrng */
	int hwrng_fd = open("/dev/hwrng", O_RDONLY | O_NONBLOCK);
	if (hwrng_fd >= 0) {
		printf("v /dev/hwrng     - Hardware TRNG available\n");
		printf("  Type: True Random Number Generator\n");
		printf("  Source: Hardware entropy (thermal noise, quantum "
		       "effects, etc.)\n");
		printf("  Quality: Highest - true randomness from physical "
		       "processes\n");
		printf("  Speed: Variable (depends on hardware entropy "
		       "generation)\n");
		close(hwrng_fd);
	} else {
		printf("x /dev/hwrng     - Hardware TRNG not available\n");
		printf("  Reason: %s\n", strerror(errno));
		if (errno == EACCES) {
			printf("  Note: /dev/hwrng typically requires root "
			       "privileges\n");
			printf("  Try: sudo rng_info [options]\n");
		}
	}
	printf("\n");

	/* Check /dev/urandom */
	int urandom_fd = open("/dev/urandom", O_RDONLY);
	if (urandom_fd >= 0) {
		printf("v /dev/urandom   - Cryptographically Secure PRNG "
		       "available\n");
		printf("  Type: Cryptographically Secure Pseudo-Random Number "
		       "Generator\n");
		printf("  Source: Entropy pool + cryptographic algorithms\n");
		printf("  Quality: High - cryptographically secure, "
		       "non-blocking\n");
		printf("  Speed: Fast and consistent\n");
		close(urandom_fd);
	} else {
		printf("x /dev/urandom   - CSPRNG not available\n");
		printf("  Reason: %s\n", strerror(errno));
	}
	printf("\n");

	/* Check /dev/random for comparison */
	int random_fd = open("/dev/random", O_RDONLY | O_NONBLOCK);
	if (random_fd >= 0) {
		printf("v /dev/random    - Blocking entropy pool available\n");
		printf("  Type: Blocking cryptographically secure RNG\n");
		printf("  Source: Entropy pool (blocks when entropy is low)\n");
		printf("  Quality: High - but can cause performance issues\n");
		printf("  Speed: Variable (may block)\n");
		close(random_fd);
	} else {
		printf("x /dev/random    - Blocking RNG not available\n");
		printf("  Reason: %s\n", strerror(errno));
	}
	printf("\n");

	printf("v rand()         - Standard PRNG (always available)\n");
	printf("  Type: Linear Congruential Generator (or similar)\n");
	printf("  Source: Deterministic algorithm with seed\n");
	printf("  Quality: Low - predictable, not cryptographically secure\n");
	printf("  Speed: Very fast\n");
	printf("\n");

	printf("Recommendation for Monte Carlo simulations:\n");
	printf("- /dev/hwrng: Best for research requiring true randomness\n");
	printf("- /dev/urandom: Excellent for most practical applications\n");
	printf("- rand(): Adequate for basic simulations, fast but "
	       "predictable\n");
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
		printf("Suggestion: Use 'sudo rng_info [options]' to access "
		       "hardware "
		       "RNG\n");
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

/**
 * Show detailed entropy pool information (Linux-specific)
 */
static void show_entropy_info(void)
{
	printf("System Entropy Information:\n");
	printf("==========================\n\n");

	/* Try to read entropy available count */
	FILE *entropy_avail =
		fopen("/proc/sys/kernel/random/entropy_avail", "r");
	if (entropy_avail) {
		int entropy_bits;
		if (fscanf(entropy_avail, "%d", &entropy_bits) == 1) {
			printf("Available entropy: %d bits\n", entropy_bits);
		}
		fclose(entropy_avail);
	}

	/* Try to read pool size */
	FILE *poolsize = fopen("/proc/sys/kernel/random/poolsize", "r");
	if (poolsize) {
		int pool_bits;
		if (fscanf(poolsize, "%d", &pool_bits) == 1) {
			printf("Entropy pool size: %d bits\n", pool_bits);
		}
		fclose(poolsize);
	}

	/* Check urandom min reseed count */
	FILE *urandom_min =
		fopen("/proc/sys/kernel/random/urandom_min_reseed_secs", "r");
	if (urandom_min) {
		int min_reseed;
		if (fscanf(urandom_min, "%d", &min_reseed) == 1) {
			printf("Urandom minimum reseed: %d seconds\n",
			       min_reseed);
		}
		fclose(urandom_min);
	}

	printf("\n");
}

static void print_usage(const char *prog_name)
{
	printf("Usage: %s [options]\n", prog_name);
	printf("  -r               Show RNG source information (default)\n");
	printf("  -u               Show user/permission information\n");
	printf("  -e               Show entropy pool information\n");
	printf("  -a               Show all information\n");
	printf("  -h               Show this help\n");
	printf("\n");
	printf("Random Number Generator Priority:\n");
	printf("  1. /dev/hwrng    - Hardware TRNG (true randomness)\n");
	printf("  2. /dev/urandom  - Cryptographically secure PRNG\n");
	printf("  3. rand()        - Standard PRNG fallback\n");
}

int main(int argc, char *argv[])
{
	int show_rng_info = 0;
	int show_user_info = 0;
	int show_entropy_info_flag = 0;
	int show_all = 0;
	int opt;

	/* Parse command line arguments */
	while ((opt = getopt(argc, argv, "rueah")) != -1) {
		switch (opt) {
		case 'r':
			show_rng_info = 1;
			break;
		case 'u':
			show_user_info = 1;
			break;
		case 'e':
			show_entropy_info_flag = 1;
			break;
		case 'a':
			show_all = 1;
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

	/* If no specific option given, show RNG info by default */
	if (!show_rng_info && !show_user_info && !show_entropy_info_flag &&
	    !show_all) {
		show_rng_info = 1;
	}

	/* Show all information if -a flag is used */
	if (show_all) {
		show_rng_info = 1;
		show_user_info = 1;
		show_entropy_info_flag = 1;
	}

	/* Show requested information */
	if (show_rng_info) {
		show_rng_info_func();
		if (show_user_info || show_entropy_info_flag) {
			printf("\n");
		}
	}

	if (show_user_info) {
		show_user_info_func();
		if (show_entropy_info_flag) {
			printf("\n");
		}
	}

	if (show_entropy_info_flag) {
		show_entropy_info();
	}

	return 0;
}
