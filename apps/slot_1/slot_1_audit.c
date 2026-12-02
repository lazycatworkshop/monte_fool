/* slot_1_audit.c - A program to check the slot_1 for RTP compliance.
 * The bet per spin, payout for jackpot, and the number of trials are
 * taken from commandline arguments.
 */
#include "slot_1_common.h"

#include <fcntl.h>
#include <getopt.h>
#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

static int get_core_count(void)
{
	long n = sysconf(_SC_NPROCESSORS_ONLN);
	if (n < 1) {
		perror("sysconf");
		return 1; /* fallback */
	}
	return (int)n;
}

typedef struct {
	int fd;
	int bet;
	int payout;
	int trials;
	double spent; /* output */
	double gains; /* output */
} slot_thread_data_t;

/* Thread function to simulate the slot machine */
static void *simulate_slot(void *arg)
{
	slot_thread_data_t *data = (slot_thread_data_t *)arg;
	int fd = data->fd;
	int bet = data->bet;
	int payout = data->payout;
	int trials = data->trials;
	double *spent = &data->spent;
	double *gains = &data->gains;

	for (int i = 0; i < trials; i++) {
		int reels[NUM_REELS];
		spin_reels(fd, reels);

		*spent += bet;

		if (check_win(reels)) {
			*gains += payout;
		}
	}

	pthread_exit(NULL);
}

int main(int argc, char *argv[])
{
	int bet = 1; /* Bet per line */
	int payout = 10; /* Jackpot payout */
	int trials = 1000; /* Default number of trials */

	int opt;
	while ((opt = getopt(argc, argv, "b:p:t:h")) != -1) {
		switch (opt) {
		case 'b':
			bet = atoi(optarg);
			break;
		case 'p':
			payout = atoi(optarg);
			break;
		case 't':
			trials = atoi(optarg);
			break;
		case 'h':
			printf("Usage: %s [-h] [-b bet] [-p payout] [-t "
			       "trials]\n",
			       argv[0]);
			return EXIT_SUCCESS;
		default:
			fprintf(stderr,
				"Usage: %s [-h] [-b bet] [-p payout] [-t "
				"trials]\n",
				argv[0]);
			return EXIT_FAILURE;
		}
	}

	if (optind < argc) {
		fprintf(stderr, "%s: unexpected operand '%s'\n", argv[0],
			argv[optind]);
		return EXIT_FAILURE;
	}

	int fd = open(RNG_DEV, O_RDONLY);
	if (fd == -1) {
		perror("Failed to open RNG device");
		return EXIT_FAILURE;
	}

	int core_count = get_core_count();
	while ((trials % core_count) != 0) {
		core_count--;
		if (core_count == 1)
			break;
	}
	pthread_t threads[core_count];

	printf("Bet per line: %d\n", bet);
	printf("Payout for jackpot: %d\n", payout);
	printf("Number of trials: %d\n", trials);

	slot_thread_data_t thread_data[core_count];
	for (int i = 0; i < core_count; i++) {
		thread_data[i].fd = fd;
		thread_data[i].bet = bet;
		thread_data[i].payout = payout;
		thread_data[i].trials = trials / core_count;
		thread_data[i].spent = 0;
		thread_data[i].gains = 0;
		pthread_create(&threads[i], NULL, simulate_slot,
			       (void *)&thread_data[i]);
	}

	double spent = 0;
	double gains = 0;
	for (int i = 0; i < core_count; i++) {
		pthread_join(threads[i], NULL);
		spent += thread_data[i].spent;
		gains += thread_data[i].gains;
	}

	/* Theoretical - 1 spin */
	double e_rtp = ((NUM_SYMBOLS * payout) / pow(NUM_SYMBOLS, NUM_REELS)) /
		       (double)bet; /* payout * winning probability / bet */
	double ev = e_rtp - 1.0; /* gain - bet */
	printf("Theoretical RTP: %.2f%%\n", e_rtp * 100);
	printf("EV: %.4f\n", ev);

	/* Real */
	printf("Total Bets: %.0f\n", spent);
	printf("Total gains: %.0f\n", gains);
	double rtp = gains / spent;
	printf("RTP: %.2f%%\n", rtp * 100);
	printf("Average: %.4f\n", rtp - bet);

	close(fd);

	return EXIT_SUCCESS;
}
