/* slot_1.h - header file for slot_1 programs. */
#ifndef SLOT_1_H
#define SLOT_1_H

#define NUM_REELS 3
#define NUM_SYMBOLS 5

#if 0
/* PRNG, Non-blocking for development. */
#define RNG_DEV "/dev/urandom"
#else
/* Note not available on all platforms */
#define RNG_DEV "/dev/hwrng"
#endif

extern const char *const symbols[NUM_SYMBOLS];

void spin_reels(int rng, int reels[]);
void display_reels(const int reels[]);
int check_win(const int reels[]);

#endif /* SLOT_1_H */
