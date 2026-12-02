#include "lib_generators.h"

#include <errno.h>
#include <fcntl.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* Global flag for testing PRNG fallback */
static int force_prng_fallback = 0;

/**
 * roll_die - Generate a fair random die roll using rejection sampling
 * @sides: Number of sides on the die (must be > 0)
 *
 * Uses rejection sampling to avoid modulo bias that occurs when RAND_MAX+1
 * is not evenly divisible by the number of sides. The simple rand() % sides
 * approach creates bias because the last fragment has fewer than @sides
 * elements, making lower numbers more likely.
 *
 * Solution: Only use random numbers from the largest range that is
 * evenly divisible by @sides, rejecting numbers in the biased fragment.
 *
 * Return: Random integer between 1 and @sides (inclusive), or -1 on error
 */
int roll_die(int sides)
{
	int max_valid, random_num;

	/* Validate input */
	if (sides <= 0)
		return -1;

	/* Handle edge case where sides is 1 */
	if (sides == 1)
		return 1;

	/*
	 * Calculate the largest multiple of sides that fits in RAND_MAX
	 * This ensures we only use random numbers from a range that is
	 * evenly divisible by sides, eliminating modulo bias.
	 */
	max_valid = (RAND_MAX / sides) * sides;

	do {
		random_num = rand();
	} while (random_num >= max_valid);

	return (random_num % sides) + 1;
}

/**
 * set_prng_fallback - Control PRNG fallback mode for testing
 * @force: If non-zero, forces fallback to rand() even if hardware RNG is
 * available
 */
void set_prng_fallback(int force)
{
	force_prng_fallback = force;
}

/**
 * get_random_bytes - Get random bytes from hardware RNG with fallback hierarchy
 * Priority: /dev/hwrng -> /dev/urandom -> fail
 * @buffer: Buffer to store random bytes
 * @size: Number of bytes to read
 * @return: 0 on success, -1 on failure
 */
int get_random_bytes(void *buffer, size_t size)
{
	static int hwrng_fd = -1;
	static int urandom_fd = -1;
	static int hwrng_available =
		1; /* Assume available until proven otherwise */
	static int hwrng_failed = 0;
#ifdef DEBUG
	static uint64_t call_count = 0;
	call_count++;
#endif

	/* Check if test mode should force fallback */
	if (force_prng_fallback) {
		return -1;
	}

	/* Try /dev/hwrng first (true TRNG) */
	if (hwrng_available && !hwrng_failed) {
		if (hwrng_fd == -1) {
			hwrng_fd = open("/dev/hwrng", O_RDONLY | O_NONBLOCK);
			if (hwrng_fd == -1) {
				hwrng_available = 0;
#ifdef DEBUG
				if (errno == EACCES) {
					printf("Info: Hardware RNG "
					       "(/dev/hwrng) requires root "
					       "privileges, using "
					       "/dev/urandom\n");
					printf("Note: For true hardware "
					       "randomness, run with: sudo %s "
					       "[options]\n",
					       getenv("_") ? getenv("_")
							   : "program");
				} else {
					printf("Info: Hardware RNG "
					       "(/dev/hwrng) not available "
					       "(%s), using /dev/urandom\n",
					       strerror(errno));
				}
#endif
				goto try_urandom;
			} else {
#ifdef DEBUG
				printf("Info: Using hardware RNG (/dev/hwrng) "
				       "for true random numbers\n");
#endif
			}
		}

		/* Try to read from hwrng */
		size_t bytes_read = 0;
		unsigned char *buf = (unsigned char *)buffer;

		while (bytes_read < size) {
			ssize_t result = read(hwrng_fd, buf + bytes_read,
					      size - bytes_read);
			if (result < 0) {
				if (errno == EINTR) {
					continue; /* Interrupted, try again */
				}
				if (errno == EAGAIN || errno == EWOULDBLOCK) {
					/* Hardware RNG temporarily unavailable
					 */
					hwrng_failed = 1;
#ifdef DEBUG
					printf("Warning: @#%lu call, Hardware "
					       "RNG temporarily unavailable, "
					       "falling back to /dev/urandom\n",
					       call_count);
#endif
					goto try_urandom;
				}
				/* Other error, mark as failed and fallback */
				hwrng_failed = 1;
				goto try_urandom;
			}
			if (result == 0) {
				/* Unexpected EOF, fallback */
				hwrng_failed = 1;
				goto try_urandom;
			}
			bytes_read += result;
		}
		return 0; /* Success with hwrng */
	}

try_urandom:
	/* Fallback to /dev/urandom (CSPRNG) */
	if (urandom_fd == -1) {
		urandom_fd = open("/dev/urandom", O_RDONLY);
		if (urandom_fd == -1) {
			return -1;
		}
		if (!hwrng_available && !hwrng_failed) {
#ifdef DEBUG
			printf("Info: Using /dev/urandom (cryptographically "
			       "secure PRNG)\n");
#endif
		}
	}
	size_t bytes_read = 0;
	unsigned char *buf = (unsigned char *)buffer;

	while (bytes_read < size) {
		ssize_t result =
			read(urandom_fd, buf + bytes_read, size - bytes_read);
		if (result < 0) {
			if (errno == EINTR) {
				continue; /* Interrupted, try again */
			}
			return -1; /* Real error */
		}
		if (result == 0) {
			return -1; /* Unexpected EOF */
		}
		bytes_read += result;
	}

	return 0;
}

/**
 * generate_random_int() - Generate a random integer within a specified range
 * @min: The minimum value of the range (inclusive)
 * @max: The maximum value of the range (inclusive)
 *
 * This function generates a random integer, default to TRNG and falls back
 * to PRNG if TRNG fails, between the specified minimum and maximum values,
 * inclusive of both endpoints.
 *
 * Return: A random integer in the range [min, max]
 */
int generate_random_int(int rng, int min, int max)
{
	if (rng) {
		/* Use hardware RNG */
		int range = max - min;
		int random_value;
		if (get_random_bytes(&random_value, sizeof(random_value)) ==
		    0) {
			/* Scale to desired range */
			random_value = abs(random_value) % range;
			return min + random_value;
		} else {
			/* Fallback to PRNG on failure */
			fprintf(stderr, "Warning: Hardware RNG failed, "
					"falling back to PRNG\n");
		}
	}
	/* Use PRNG */
	return min + (rand() % (max - min));
}

/** roll_die_trng - TRNG version of roll_die */
int roll_die_trng(int sides)
{
	int max_valid, random_num;

	/* Validate input */
	if (sides <= 0)
		return -1;

	/* Handle edge case where sides is 1 */
	if (sides == 1)
		return 1;

	/*
	 * Calculate the largest multiple of sides that fits in RAND_MAX
	 * This ensures we only use random numbers from a range that is
	 * evenly divisible by sides, eliminating modulo bias.
	 */
	max_valid = (RAND_MAX / sides) * sides;

	do {
		random_num = generate_random_int(1, 0, RAND_MAX);
	} while (random_num >= max_valid);

	return (random_num % sides) + 1;
}

/**
 * Generate uniform random number in [0, 1) using TRNG
 * @return: Random double in [0, 1), or -1.0 on error
 */
static double uniform_random_trng(void)
{
	uint32_t rand_val;

	if (get_random_bytes(&rand_val, sizeof(rand_val)) != 0) {
		return -1.0; /* Error indicator */
	}

	/* Convert to [0, 1) range */
	return (double)rand_val / ((double)UINT32_MAX + 1.0);
}

/**
 * uniform_random - Generate uniform random number in [0, 1) using PRNG
 * Uses rand() as the underlying PRNG
 * @return: Random double in [0, 1)
 */
double uniform_random(void)
{
	return (double)rand() / ((double)RAND_MAX + 1.0);
}

/**
 * normal_random - Box-Muller transform to generate normal random variables
 * Returns a normally distributed random number with mean=0, std=1
 * Uses rand() as the underlying PRNG
 */
double normal_random(void)
{
	static int has_spare = 0;
	static double spare;

	if (has_spare) {
		has_spare = 0;
		return spare;
	}

	has_spare = 1;
	static double u, v, mag;

	do {
		u = (double)rand() / RAND_MAX * 2.0 - 1.0;
		v = (double)rand() / RAND_MAX * 2.0 - 1.0;
		mag = u * u + v * v;
	} while (mag >= 1.0 || mag == 0.0);

	mag = sqrt(-2.0 * log(mag) / mag);
	spare = v * mag;
	return u * mag;
}

/**
 * normal_random_trng - Box-Muller transform using TRNG with fallback to PRNG
 * Returns a normally distributed random number with mean=0, std=1
 * Uses hardware RNG hierarchy: /dev/hwrng -> /dev/urandom -> rand()
 */
double normal_random_trng(void)
{
	static int has_spare = 0;
	static double spare;
	static int trng_failed = 0;

	/* If TRNG previously failed, use PRNG fallback */
	if (trng_failed) {
		return normal_random();
	}

	if (has_spare) {
		has_spare = 0;
		return spare;
	}

	has_spare = 1;
	double u, v, mag;

	do {
		u = uniform_random_trng();
		v = uniform_random_trng();

		/* Check if TRNG failed */
		if (u < 0.0 || v < 0.0) {
			trng_failed = 1;
#ifdef DEBUG
			fprintf(stderr,
				"Warning: TRNG failed, falling back to PRNG\n");
#endif
			return normal_random();
		}

		/* Convert to [-1, 1) range */
		u = u * 2.0 - 1.0;
		v = v * 2.0 - 1.0;
		mag = u * u + v * v;
	} while (mag >= 1.0 || mag == 0.0);

	mag = sqrt(-2.0 * log(mag) / mag);
	spare = v * mag;
	return u * mag;
}
