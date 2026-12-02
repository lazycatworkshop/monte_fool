/* lib_stats.h - statistics helper for sp500_dist
 *
 * Exports the `struct statistics` and the `calculate_statistics` function.
 */
#ifndef STATS_H
#define STATS_H

#include <stddef.h>

struct statistics {
	double min;
	double max;
	double mean;
	double stddev;
};

/* Streaming statistics state for incremental computation */
struct streaming_stats {
	int count;
	double min;
	double max;
	double mean;
	double M2; /* Sum of squares of differences from mean (Welford) */
};

/* calculate_statistics - compute min, max, mean and stddev for data
 * @data: pointer to array of double values
 * @count: number of elements in @data
 * @use_sample: 1 for sample stddev (N-1), 0 for population stddev (N)
 * @stats: output struct to be filled
 */
void calculate_statistics(const double *data, int count, int use_sample,
			  struct statistics *stats);

/* init_streaming_stats - initialize streaming statistics state */
void init_streaming_stats(struct streaming_stats *stream);

/* update_streaming_stats - add a new value to streaming statistics
 * @stream: streaming statistics state
 * @value: new data point to add
 */
void update_streaming_stats(struct streaming_stats *stream, double value);

/* finalize_streaming_stats - compute final statistics from streaming state
 * @stream: streaming statistics state
 * @use_sample: 1 for sample stddev (N-1), 0 for population stddev (N)
 * @stats: output struct to be filled
 */
void finalize_streaming_stats(const struct streaming_stats *stream,
			      int use_sample, struct statistics *stats);

#endif /* STATS_H */
