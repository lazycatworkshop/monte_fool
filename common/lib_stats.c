/* stats.c - Welford implementation of statistics for sp500_dist */
#include "lib_stats.h"

#include <math.h>

/**
 * calculate_statistics - compute min, max, mean and standard deviation
 * @data: pointer to an array of double values
 * @count: number of elements in @data
 * @use_sample: 1 for sample stddev (N-1), 0 for population stddev (N)
 * @stats: pointer to a struct statistics to be filled with results
 *
 * Uses Welford's online algorithm for numerical stability. If @count is
 * less than or equal to zero, all fields in @stats are set to 0. When
 * @use_sample is 1, computes sample standard deviation (division by N-1).
 * When @use_sample is 0, computes population standard deviation (division by
 * N). For sample standard deviation, if @count <= 1, stddev is set to 0.
 */
void calculate_statistics(const double *data, int count, int use_sample,
			  struct statistics *stats)
{
	if (count <= 0) {
		stats->min = 0.0;
		stats->max = 0.0;
		stats->mean = 0.0;
		stats->stddev = 0.0;
		return;
	}

	double mean = 0.0;
	double M2 = 0.0;
	double min = data[0];
	double max = data[0];

	for (int i = 0; i < count; i++) {
		double x = data[i];
		if (x < min)
			min = x;
		if (x > max)
			max = x;

		double delta = x - mean;
		mean += delta / (i + 1);
		double delta2 = x - mean;
		M2 += delta * delta2;
	}

	stats->min = min;
	stats->max = max;
	stats->mean = mean;

	/* Calculate standard deviation based on use_sample flag */
	if (use_sample) {
		/* Sample standard deviation: sqrt(M2 / (N-1)) when count > 1 */
		if (count > 1)
			stats->stddev = sqrt(M2 / (double)(count - 1));
		else
			stats->stddev = 0.0;
	} else {
		/* Population standard deviation: sqrt(M2 / N) when count > 0 */
		if (count > 0)
			stats->stddev = sqrt(M2 / (double)count);
		else
			stats->stddev = 0.0;
	}
}

void init_streaming_stats(struct streaming_stats *stream)
{
	stream->count = 0;
	stream->min = 0.0;
	stream->max = 0.0;
	stream->mean = 0.0;
	stream->M2 = 0.0;
}

void update_streaming_stats(struct streaming_stats *stream, double value)
{
	stream->count++;

	/* Update min/max */
	if (stream->count == 1) {
		stream->min = value;
		stream->max = value;
	} else {
		if (value < stream->min)
			stream->min = value;
		if (value > stream->max)
			stream->max = value;
	}

	/* Welford's online algorithm for mean and variance */
	double delta = value - stream->mean;
	stream->mean += delta / (double)stream->count;
	double delta2 = value - stream->mean;
	stream->M2 += delta * delta2;
}

void finalize_streaming_stats(const struct streaming_stats *stream,
			      int use_sample, struct statistics *stats)
{
	if (stream->count <= 0) {
		stats->min = 0.0;
		stats->max = 0.0;
		stats->mean = 0.0;
		stats->stddev = 0.0;
		return;
	}

	stats->min = stream->min;
	stats->max = stream->max;
	stats->mean = stream->mean;

	/* Calculate standard deviation based on use_sample flag */
	if (use_sample) {
		/* Sample standard deviation: sqrt(M2 / (N-1)) when count > 1 */
		if (stream->count > 1)
			stats->stddev =
				sqrt(stream->M2 / (double)(stream->count - 1));
		else
			stats->stddev = 0.0;
	} else {
		/* Population standard deviation: sqrt(M2 / N) when count > 0 */
		if (stream->count > 0)
			stats->stddev =
				sqrt(stream->M2 / (double)stream->count);
		else
			stats->stddev = 0.0;
	}
}
