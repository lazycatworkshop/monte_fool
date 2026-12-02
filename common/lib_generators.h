#ifndef LIB_GENERATORS_H
#define LIB_GENERATORS_H

#include <stddef.h>

/**
 * roll_die - Generate a fair random die roll using rejection sampling
 * @sides: Number of sides on the die (must be > 0)
 *
 * Uses rejection sampling to avoid modulo bias that occurs when RAND_MAX+1
 * is not evenly divisible by the number of sides. The simple rand() % sides
 * approach creates bias because the last fragment has fewer than @sides
 * elements, making lower numbers more likely.
 *
 * Return: Random integer between 1 and @sides (inclusive), or -1 on error
 */
int roll_die(int sides);

/**
 * roll_dice - Generate a fair 6-sided dice roll
 *
 * Convenience function for rolling a standard 6-sided dice.
 * Uses roll_die(6) internally.
 *
 * Return: Random integer between 1 and 6 (inclusive)
 */
static inline int roll_dice(void)
{
	return roll_die(6);
}

/**
 * get_random_bytes - Get random bytes from hardware RNG with fallback hierarchy
 * Priority: /dev/hwrng -> /dev/urandom -> fail
 * @buffer: Buffer to store random bytes
 * @size: Number of bytes to read
 * @return: 0 on success, -1 on failure
 */
int get_random_bytes(void *buffer, size_t size);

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
int generate_random_int(int rng, int min, int max);

int roll_die_trng(int sides);
static inline int roll_dice_trng(void)
{
	return roll_die_trng(6);
}

/**
 * normal_random - Box-Muller transform to generate normal random
 * variables Returns a normally distributed random number with mean=0,
 * std=1 Uses rand() as the underlying PRNG
 * @return: Normal random variable N(0,1)
 */
double normal_random(void);

/**
 * normal_random_trng - Box-Muller transform using TRNG with fallback to PRNG
 * Returns a normally distributed random number with mean=0, std=1
 * Uses hardware RNG hierarchy: /dev/hwrng -> /dev/urandom -> rand()
 * @return: Normal random variable N(0,1)
 */
double normal_random_trng(void);

/**
 * set_prng_fallback - Control PRNG fallback mode for testing
 * @force: If non-zero, forces fallback to rand() even if hardware RNG is
 * available
 */
void set_prng_fallback(int force);

/**
 * uniform_random - Generate uniform random number in [0, 1) using PRNG
 * Uses rand() as the underlying PRNG
 * @return: Random double in [0, 1)
 */
double uniform_random(void);

/**
 * get_normal - Generates a normally distributed random number
 * @mean: The desired mean of the distribution
 * @sigma: The desired standard deviation of the distribution
 * * Automatically handles the TRNG/PRNG fallback hierarchy and Box-Muller
 * pooling. Returns a value scaled to the requested mean and standard deviation.
 */
static inline double get_normal(double mean, double sigma)
{
	/* Simply call the robust TRNG/PRNG stack and scale the result */
	return mean + sigma * normal_random_trng();
}

#endif /* LIB_GENERATORS_H */
