/* slot_1.c - A program simulating a simple slot machine with 3 reels, 1 line.
 * and 5 symbols. The bet (default to $1) and payout (default to $10) are taken
 * from the commandline.
 */

#include "slot_1_common.h"

#include <fcntl.h>
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	int bet = 1; /* Bet per line */
	int payout = 10; /* Jackpot payout */

	int opt;
	while ((opt = getopt(argc, argv, "b:p:h")) != -1) {
		switch (opt) {
		case 'b':
			bet = atoi(optarg);
			break;
		case 'p':
			payout = atoi(optarg);
			break;
		case 'h':
			printf("Usage: %s [-h] [-b bet] [-p payout]\n",
			       argv[0]);
			return EXIT_SUCCESS;
		default:
			fprintf(stderr, "Usage: %s [-h] [-b bet] [-p payout]\n",
				argv[0]);
			return EXIT_FAILURE;
		}
	}

	if (optind < argc) {
		fprintf(stderr, "%s: unexpected operand '%s'\n", argv[0],
			argv[optind]);
		return EXIT_FAILURE;
	}

	int reels[NUM_REELS];
	char play;

	int fd = open(RNG_DEV, O_RDONLY);
	if (fd == -1) {
		perror("Failed to open RNG device");
		return EXIT_FAILURE;
	}

	printf("Welcome to the Virtual Slot Machine!\n");
	printf("Match all 3 symbols to win!\n");

	int spent = 0; /* Accumulated bets */
	int winnings = 0; /* Accumulated winnings */
	do {
		printf("\nPress 's' to spin or 'q' to quit: ");
		if ((scanf(" %c", &play)) != 1) {
			close(fd);
			return EXIT_FAILURE;
		}

		if (play == 's') {
			spin_reels(fd, reels);
			display_reels(reels);
			spent += bet;

			if (check_win(reels)) {
				printf("JACKPOT! You matched all three "
				       "symbols!\n");
				winnings +=
					payout; /* Add winnings for jackpot */
			} else {
				printf("No win. Try again!\n");
			}

			printf("Total Bets: $%d\n", spent);
			printf("Total Winnings: $%d\n", winnings);
		}

	} while (play != 'q');

	printf("Thanks for playing!\n");

	close(fd);

	return EXIT_SUCCESS;
}
