# Slot Machines
Imagine a simple slot machine which has three reels, five symbols, and the only winning condition is the symbols of the three reels agree. Each spin cost $1 and the jackpot pays $20. Let's give it a try.

```console
$ sudo ./slot_1 -h
Usage: ./slot_1 [-b bet] [-p payout]
$ sudo ./slot_1 -b 1 -p 20
Welcome to the Virtual Slot Machine!
Match all 3 symbols to win!

Press 's' to spin or 'q' to quit: s
Spinning...
[Seven] [Cherry] [Bell] 
No win. Try again!
Total Bets: $1
Total Winnings: $0

Press 's' to spin or 'q' to quit: s
Spinning...
[Seven] [Seven] [Bell] 
No win. Try again!
Total Bets: $2
Total Winnings: $0

Press 's' to spin or 'q' to quit: s
Spinning...
[Bell] [Lemon] [Bell] 
No win. Try again!
Total Bets: $3
Total Winnings: $0

Press 's' to spin or 'q' to quit: s
Spinning...
[Lemon] [Cherry] [Seven] 
No win. Try again!
Total Bets: $4
Total Winnings: $0

Press 's' to spin or 'q' to quit: s
Spinning...
[Seven] [Lemon] [Seven] 
No win. Try again!
Total Bets: $5
Total Winnings: $0

Press 's' to spin or 'q' to quit: s
Spinning...
[Bell] [Bell] [Cherry] 
No win. Try again!
Total Bets: $6
Total Winnings: $0

Press 's' to spin or 'q' to quit: s
Spinning...
[Seven] [Bell] [Bell] 
No win. Try again!
Total Bets: $7
Total Winnings: $0

Press 's' to spin or 'q' to quit: s
Spinning...
[Cherry] [Seven] [Cherry] 
No win. Try again!
Total Bets: $8
Total Winnings: $0

Press 's' to spin or 'q' to quit: s
Spinning...
[Seven] [Seven] [Cherry] 
No win. Try again!
Total Bets: $9
Total Winnings: $0

Press 's' to spin or 'q' to quit: s
Spinning...
[Bell] [Bell] [Cherry] 
No win. Try again!
Total Bets: $10
Total Winnings: $0

Press 's' to spin or 'q' to quit: s
Spinning...
[Lemon] [Orange] [Cherry] 
No win. Try again!
Total Bets: $11
Total Winnings: $0

Press 's' to spin or 'q' to quit: s
Spinning...
[Cherry] [Orange] [Lemon] 
No win. Try again!
Total Bets: $12
Total Winnings: $0

Press 's' to spin or 'q' to quit: s
Spinning...
[Bell] [Bell] [Cherry] 
No win. Try again!
Total Bets: $13
Total Winnings: $0

Press 's' to spin or 'q' to quit: s
Spinning...
[Cherry] [Cherry] [Lemon] 
No win. Try again!
Total Bets: $14
Total Winnings: $0

Press 's' to spin or 'q' to quit: s
Spinning...
[Lemon] [Seven] [Cherry] 
No win. Try again!
Total Bets: $15
Total Winnings: $0

Press 's' to spin or 'q' to quit: s
Spinning...
[Cherry] [Bell] [Seven] 
No win. Try again!
Total Bets: $16
Total Winnings: $0

Press 's' to spin or 'q' to quit: s
Spinning...
[Cherry] [Orange] [Bell] 
No win. Try again!
Total Bets: $17
Total Winnings: $0

Press 's' to spin or 'q' to quit: s
Spinning...
[Seven] [Bell] [Bell] 
No win. Try again!
Total Bets: $18
Total Winnings: $0

Press 's' to spin or 'q' to quit: s
Spinning...
[Seven] [Orange] [Seven] 
No win. Try again!
Total Bets: $19
Total Winnings: $0

Press 's' to spin or 'q' to quit: s
Spinning...
[Seven] [Lemon] [Seven] 
No win. Try again!
Total Bets: $20
Total Winnings: $0

Press 's' to spin or 'q' to quit: s
Spinning...
[Cherry] [Orange] [Lemon] 
No win. Try again!
Total Bets: $21
Total Winnings: $0

Press 's' to spin or 'q' to quit: q
Thanks for playing!
$ 
```
Nevada law requires slot machines to have a minimum payout percentage, usually around 75%, so called RTP percentage. RTP, Return to Player is the expected amount of wagered money that a slot machine will pay back to the player **over time**. RTP percentage is the ratio of payout over the bet.

Our play did not exhibit the expected RTP percentage. We want to check it out. First, the core of the slot machine is the random number generator, RNG. Every time we push the button, the RNG determines the outcome. The spinning reels are just for entertainment. Regulators verify that the machine’s RNG operates completely independent of past outcomes. Under Nevada law, a machine cannot "compensate" for a long winning or losing streak; every spin must be entirely independent and unpredictable.

First, the slot machine's RNG:

```c
#define RNG_DEV "/dev/hwrng"
```

```console
$ sudo ../rng_info/rng_info 
Random Number Generator Information:
====================================

v /dev/hwrng     - Hardware TRNG available
  Type: True Random Number Generator
  Source: Hardware entropy (thermal noise, quantum effects, etc.)
  Quality: Highest - true randomness from physical processes
  Speed: Variable (depends on hardware entropy generation)

v /dev/urandom   - Cryptographically Secure PRNG available
  Type: Cryptographically Secure Pseudo-Random Number Generator
  Source: Entropy pool + cryptographic algorithms
  Quality: High - cryptographically secure, non-blocking
  Speed: Fast and consistent

v /dev/random    - Blocking entropy pool available
  Type: Blocking cryptographically secure RNG
  Source: Entropy pool (blocks when entropy is low)
  Quality: High - but can cause performance issues
  Speed: Variable (may block)

v rand()         - Standard PRNG (always available)
  Type: Linear Congruential Generator (or similar)
  Source: Deterministic algorithm with seed
  Quality: Low - predictable, not cryptographically secure
  Speed: Very fast

Recommendation for Monte Carlo simulations:
- /dev/hwrng: Best for research requiring true randomness
- /dev/urandom: Excellent for most practical applications
- rand(): Adequate for basic simulations, fast but predictable
$ 
```

It is a True Random Number Generator, TRNG.

This slot machine has three reels and each reel has five symbols, so there are total

$$
5 \times 5 \times 5 = 125
$$

possible combinations. The only winning condition is the symbols of the three reels are the same, that is,

- Cherry, Cherry, Cherry
- Lemon, Lemon, Lemon
- Orange, Orange, Orange
- Bell, Bell, Bell
- Seven, Seven, Seven

There are five winning combinations out of total 125 combinations. Therefor, the chance of winning is:

$$
\frac{5}{125}
$$

For one spin, the theoretical payout is the Jackpot payout multiply the possibility of winning:

$$
\$20 \times (\frac{5}{125)}) = \$0.8
$$

The RPT percentage is:

$$
\frac{0.8}{1}=0.8=80\%
$$

The RTP is greater than the minimum requirement. We did not see that return in our plays.

```console
$ sudo ./slot_1_audit -h
./slot_1_audit: invalid option -- 'h'
Usage: ./slot_1_audit [-b bet] [-p payout] [-t trials]
$ sudo ./slot_1_audit -b 1 -p 20 -t 100
Bet per line: 1
Payout for jackpot: 20
Number of trials: 100
Theoretical RTP: 80.00%
EV: -0.2000
Total Bets: 100
Total gains: 60
RTP: 60.00%
Average: -0.4000
$ sudo ./slot_1_audit -b 1 -p 20 -t 100
Bet per line: 1
Payout for jackpot: 20
Number of trials: 100
Theoretical RTP: 80.00%
EV: -0.2000
Total Bets: 100
Total gains: 60
RTP: 60.00%
Average: -0.4000
$ sudo ./slot_1_audit -b 1 -p 20 -t 1000000
Bet per line: 1
Payout for jackpot: 20
Number of trials: 1000000
Theoretical RTP: 80.00%
EV: -0.2000
Total Bets: 1000000
Total gains: 798780
RTP: 79.88%
Average: -0.2012
$ sudo ./slot_1_audit -b 1 -p 20 -t 1000000
Bet per line: 1
Payout for jackpot: 20
Number of trials: 1000000
Theoretical RTP: 80.00%
EV: -0.2000
Total Bets: 1000000
Total gains: 799200
RTP: 79.92%
Average: -0.2008
$ 
```

The devil is the key word, **over time**. Casinos do not need to interfere for either dramatizing the process or catching up the RTP. Randomness is unpredictable by nature. And the result will be converged to the expected one **over time** though we never know exactly when and how the RTP is achieved. So it does not help if we try to find a machine "due for a payout". Brad Pitt, in the ending of Ocean's thirteen, before departure, did not happen to know the machine was to hit jackpot. He *arranged* it. That is unlawful.

In the auditor's test result, the EV, expected value, is the theoretical average, and the average is the real one. The EV is the RTP minus the bet:

$$
EV = \$0.8 - \$1 = \$-0.2
$$

The machine is designed to make players lose, and the reality follows it closely. 

Actually the slot machines in the Las Vegas strip give generous RTP percentages around 90-95% and they still make a lot of money. Here are some facts from Nevada:

- Total Wagered on Slots (2024): $146 billion statewide.
- Slot Revenue (2024): $10.5 billion, making up a major portion of Nevada's $15.6 billion total gaming win.
- Hold percentage (2024): Las Vegas Strip: 8.03%

Adjusting the bet and payout changes the RTP ratio.

```console
$ sudo ./slot_1_audit -b 1 -p 23 -t 1000000
Bet per line: 1
Payout for jackpot: 23
Number of trials: 1000000
Theoretical RTP: 92.00%
EV: -0.0800
Total Bets: 1000000
Total gains: 920506
RTP: 92.05%
Average: -0.0795
$ 
```

