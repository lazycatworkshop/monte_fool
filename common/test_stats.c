/* test_stats.c - Test for batch and streaming statistics */
/* assert() is required */
#if defined(NDEBUG)
#define RESTORE_ASSERT
#undef NDEBUG
#endif

#include "lib_stats.h"

#include <assert.h>
#include <math.h>

#define TOLERANCE 1e-10

static void assert_stats(const struct statistics *s, double min, double max,
			 double mean, double stddev)
{
	assert(fabs(s->min - min) < TOLERANCE);
	assert(fabs(s->max - max) < TOLERANCE);
	assert(fabs(s->mean - mean) < TOLERANCE);
	assert(fabs(s->stddev - stddev) < TOLERANCE);
}

/* Independent reference implementation */
static void calculate_statistics_alt(const double *data, int count,
				     int use_sample, struct statistics *out)
{
	double sum = 0.0;
	double sum_sq = 0.0;
	double min = data[0];
	double max = data[0];

	assert(!use_sample || count >= 2);

	for (int i = 0; i < count; i++) {
		double x = data[i];

		if (x < min)
			min = x;
		if (x > max)
			max = x;
		sum += x;
		sum_sq += x * x;
	}

	double mean = sum / count;

	out->min = min;
	out->max = max;
	out->mean = mean;

	if (use_sample)
		--count;
	if (count > 0) {
		double variance = (sum_sq / (double)count) - (mean * mean);

		out->stddev = sqrt(variance);
	} else {
		out->max = 0.0;
		out->min = 0.0;
		out->mean = 0.0;
		out->stddev = 0.0;
	}
}

static void test_calculate_statistics(void)
{
	struct statistics stats;
	struct statistics stats_alt;
	struct streaming_stats stream;
	const double data0[] = {};
	const double data1[] = {42.0};
	const double data2[] = {1.0, 2.0, 3.0, 4.0, 5.0};

	/* Empty dataset */
	calculate_statistics(data0, 0, 0, &stats);
	assert_stats(&stats, 0.0, 0.0, 0.0, 0.0);

	init_streaming_stats(&stream);
	finalize_streaming_stats(&stream, 0, &stats);
	assert_stats(&stats, 0.0, 0.0, 0.0, 0.0);

	/* Single value */
	calculate_statistics(data1, 1, 0, &stats);
	assert_stats(&stats, 42.0, 42.0, 42.0, 0.0);

	init_streaming_stats(&stream);
	update_streaming_stats(&stream, 42.0);
	finalize_streaming_stats(&stream, 0, &stats);
	assert_stats(&stats, 42.0, 42.0, 42.0, 0.0);

	/* Batch and streaming results match the reference */
	calculate_statistics_alt(data2, 5, 0, &stats_alt);
	calculate_statistics(data2, 5, 0, &stats);
	assert_stats(&stats, stats_alt.min, stats_alt.max, stats_alt.mean,
		     stats_alt.stddev);

	init_streaming_stats(&stream);
	for (int i = 0; i < 5; i++)
		update_streaming_stats(&stream, data2[i]);
	finalize_streaming_stats(&stream, 0, &stats);
	assert_stats(&stats, stats_alt.min, stats_alt.max, stats_alt.mean,
		     stats_alt.stddev);
}

int main(void)
{
	test_calculate_statistics();

	return 0;
}

#ifdef RESTORE_ASSERT
#define NDEBUG
#undef RESTORE_ASSERT
#endif
