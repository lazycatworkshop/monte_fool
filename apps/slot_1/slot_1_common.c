/* slot_1_common.c - common functions for slot_1 programs */
#include "slot_1_common.h"

#include "../../common/lib_generators.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

const char *const symbols[NUM_SYMBOLS] = {"Cherry", "Lemon", "Orange", "Bell",
					  "Seven"};

void spin_reels(int rng, int reels[])
{
	for (int i = 0; i < NUM_REELS; i++) {
		reels[i] = generate_random_int(rng, 0, NUM_SYMBOLS);
	}
}

void display_reels(const int reels[])
{
	printf("Spinning...\n");
	for (int i = 0; i < NUM_REELS; i++) {
		printf("[%s] ", symbols[reels[i]]);
	}
	printf("\n");
}

/** CheckWin - Check if all three reels have the same symbol
 * @reels: Array of reel indices
 * Return: 1 if all symbols match, 0 otherwise
 */
int check_win(const int reels[])
{
	if (reels[0] == reels[1] && reels[1] == reels[2]) {
		return 1;
	}
	return 0;
}
