/* test_generators.c - Test for random number generation functions */
/* assert() is required */
#if defined(NDEBUG)
#define RESTORE_ASSERT
#undef NDEBUG
#endif

#include "lib_generators.h"

#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define TEST_SAMPLES 10000
#define TEST_BYTES_SIZE 1000
#define TOLERANCE 0.05 /* 5% tolerance for statistical tests */

static void test_uniform_random(void)
{
	double sum = 0.0;
	double sum_sq = 0.0;
	int bin_counts[10] = {0};
	int expected_per_bin = TEST_SAMPLES / 10;

	/* Range [0, 1) */
	for (int i = 0; i < 1000; i++) {
		double val = uniform_random();

		assert(val >= 0.0 && val < 1.0);
	}

	for (int i = 0; i < TEST_SAMPLES; i++) {
		double val = uniform_random();
		int bin = (int)(val * 10);

		sum += val;
		sum_sq += val * val;
		if (bin >= 10)
			bin = 9;
		bin_counts[bin]++;
	}

	/* Uniform [0,1) has mean 1/2 and variance 1/12 */
	double mean = sum / TEST_SAMPLES;
	double variance = (sum_sq / TEST_SAMPLES) - (mean * mean);

	assert(fabs(mean - 0.5) < TOLERANCE);
	assert(fabs(variance - 1.0 / 12.0) < TOLERANCE);

	/* Allow 20% deviation per bin */
	for (int i = 0; i < 10; i++) {
		double deviation =
			fabs((double)bin_counts[i] - expected_per_bin) /
			expected_per_bin;

		assert(deviation <= 0.2);
	}
}

static void test_normal_random(void)
{
	double sum = 0.0;
	double sum_sq = 0.0;
	int within_1sigma = 0;
	int within_2sigma = 0;
	int within_3sigma = 0;

	for (int i = 0; i < TEST_SAMPLES; i++) {
		double val = normal_random();

		sum += val;
		sum_sq += val * val;
	}

	/* N(0,1) has mean 0, variance 1 */
	double mean = sum / TEST_SAMPLES;
	double variance = (sum_sq / TEST_SAMPLES) - (mean * mean);

	assert(fabs(mean) < TOLERANCE);
	assert(fabs(variance - 1.0) < TOLERANCE * 2);
	assert(fabs(sqrt(variance) - 1.0) < TOLERANCE);

	/* Empirical rule: 68-95-99.7 */
	for (int i = 0; i < TEST_SAMPLES; i++) {
		double abs_val = fabs(normal_random());

		if (abs_val <= 1.0)
			within_1sigma++;
		if (abs_val <= 2.0)
			within_2sigma++;
		if (abs_val <= 3.0)
			within_3sigma++;
	}

	assert(fabs((double)within_1sigma / TEST_SAMPLES - 0.68) < 0.05);
	assert(fabs((double)within_2sigma / TEST_SAMPLES - 0.95) < 0.05);
	assert(fabs((double)within_3sigma / TEST_SAMPLES - 0.997) < 0.01);
}

static void test_get_random_bytes(void)
{
	unsigned char buffer[TEST_BYTES_SIZE];
	unsigned char small_buf[4];
	unsigned char large_buf[4096];
	unsigned char single_byte;
	int byte_counts[256] = {0};
	int unique_bytes = 0;
	int has_nonzero = 0;

	assert(get_random_bytes(buffer, sizeof(buffer)) == 0);

	/* A buffer of all zeros is practically impossible */
	for (int i = 0; i < TEST_BYTES_SIZE; i++) {
		if (buffer[i] != 0)
			has_nonzero = 1;
		byte_counts[buffer[i]]++;
	}
	assert(has_nonzero);

	/* At least half of the possible byte values should appear */
	for (int i = 0; i < 256; i++) {
		if (byte_counts[i] > 0)
			unique_bytes++;
	}
	assert(unique_bytes >= 128);

	assert(get_random_bytes(small_buf, sizeof(small_buf)) == 0);
	assert(get_random_bytes(large_buf, sizeof(large_buf)) == 0);
	assert(get_random_bytes(&single_byte, 1) == 0);
}

static void test_generate_random_int(void)
{
	int bin_counts[10] = {0};
	int samples = 10000;
	int expected_count = samples / 10;

	/* Values fall in [min, max) */
	for (int min = -10; min <= 10; min += 5) {
		for (int max = min + 1; max <= min + 20; max += 5) {
			for (int i = 0; i < 100; i++) {
				int val = generate_random_int(0, min, max);

				assert(val >= min && val < max);
			}
		}
	}

	for (int i = 0; i < samples; i++)
		bin_counts[generate_random_int(0, 0, 10)]++;

	/* Allow 20% deviation per bin */
	for (int i = 0; i < 10; i++) {
		assert(bin_counts[i] >= expected_count * 0.8);
		assert(bin_counts[i] <= expected_count * 1.2);
	}
}

static void test_dice_functions(void)
{
	for (int sides = 2; sides <= 20; sides++) {
		for (int i = 0; i < 100; i++) {
			int roll = roll_die(sides);
			int roll_trng = roll_die_trng(sides);

			assert(roll >= 1 && roll <= sides);
			assert(roll_trng >= 1 && roll_trng <= sides);
		}
	}

	/* Invalid number of sides */
	assert(roll_die(0) == -1);
	assert(roll_die(-1) == -1);
	assert(roll_die_trng(0) == -1);
	assert(roll_die_trng(-1) == -1);

	for (int i = 0; i < 100; i++) {
		int roll = roll_dice();
		int roll_trng = roll_dice_trng();

		assert(roll >= 1 && roll <= 6);
		assert(roll_trng >= 1 && roll_trng <= 6);
	}
}

int main(void)
{
	srand(time(NULL));

	test_uniform_random();
	test_normal_random();
	test_get_random_bytes();
	test_generate_random_int();
	test_dice_functions();

	return 0;
}

#ifdef RESTORE_ASSERT
#define NDEBUG
#undef RESTORE_ASSERT
#endif
