# Rolling a Die
Long before the nicely built dice as we see in Las Vegas appear, humans had playing games with dice. At first, people did not believe in fairness because some faces, in a game, show up more frequently than others and they related to purely fortune.

Eventually, with the accumulation of observations, people found that if a die was crafted poorly, certain faces came up much often. Meanwhile numbers had more even chances if a die was built more symmetrically.

The accumulation of observations is crucial.

```console
$ ./check_dice -h
Usage: ./check_dice -r <number_of_rolls>
Options:
  -r <number_of_rolls>  Number of dice rolls to simulate (default: 1000)
  -t                    Use True Random Number Generator (TRNG)
  -v                    Increase verbosity level (can be used multiple times)
  -h                    Show this help message

Writes CSV (side,count,percentage) to stdout; diagnostics go to stderr.
$ ./check_dice -r 120 | ../tools/csv_viewer -w 10
Dice Roll Results for 120 rolls of a 6-sided dice:
+------------+------------+------------+
| side       | count      | percentage |
+------------+------------+------------+
|          1 |         22 |      18.33 |
|          2 |         21 |      17.50 |
|          3 |         20 |      16.67 |
|          4 |         19 |      15.83 |
|          5 |         24 |      20.00 |
|          6 |         14 |      11.67 |
+------------+------------+------------+
6 rows
$ ./check_dice -r 12000 | ../tools/csv_viewer -w 10
Dice Roll Results for 12000 rolls of a 6-sided dice:
+------------+------------+------------+
| side       | count      | percentage |
+------------+------------+------------+
|          1 |       1992 |      16.60 |
|          2 |       1958 |      16.32 |
|          3 |       1989 |      16.57 |
|          4 |       2048 |      17.07 |
|          5 |       1987 |      16.56 |
|          6 |       2026 |      16.88 |
+------------+------------+------------+
6 rows
$ ./check_dice -r 1200000 | ../tools/csv_viewer -w 10
Dice Roll Results for 1200000 rolls of a 6-sided dice:
+------------+------------+------------+
| side       | count      | percentage |
+------------+------------+------------+
|          1 |     200267 |      16.69 |
|          2 |     200108 |      16.68 |
|          3 |     200142 |      16.68 |
|          4 |     199974 |      16.66 |
|          5 |     199793 |      16.65 |
|          6 |     199716 |      16.64 |
+------------+------------+------------+
6 rows
$ 
```

Only a large number of trials can reveal the truth.

## Randomness
It is mid-1500s when Gerolamo Cardano raised the concept of equal likelihood [1].

```console
$ ./check_dice -r 1200000 -v
Starting simulation of 1200000 dice rolls...
Using Pseudo Random Number Generator (PRNG)
Dice Roll Results for 1200000 rolls of a 6-sided dice:
side,count,percentage
1,200326,16.69
2,200290,16.69
3,200764,16.73
4,199024,16.59
5,200011,16.67
6,199585,16.63

Fairness Analysis:
Expected percentage per side: 16.67%
RMS deviation from expected: 0.05%
Dice appears to be fair (low deviation)
$ 
```

RMS deviation, Root-Mean-Square deviation [2], used to tell us the differences between two distributions, demonstrates that we can approach the ideal situation with a mathematical formula, a pseudo random number generator.

However, the next roll with a perfect die is not as predictable.

```console
$ ./check_dice -r 1 | ../tools/csv_viewer -w 10
Dice Roll Results for 1 rolls of a 6-sided dice:
+------------+------------+------------+
| side       | count      | percentage |
+------------+------------+------------+
|          1 |          1 |     100.00 |
|          2 |          0 |       0.00 |
|          3 |          0 |       0.00 |
|          4 |          0 |       0.00 |
|          5 |          0 |       0.00 |
|          6 |          0 |       0.00 |
+------------+------------+------------+
6 rows
$ ./check_dice -r 1 | ../tools/csv_viewer -w 10
Dice Roll Results for 1 rolls of a 6-sided dice:
+------------+------------+------------+
| side       | count      | percentage |
+------------+------------+------------+
|          1 |          0 |       0.00 |
|          2 |          1 |     100.00 |
|          3 |          0 |       0.00 |
|          4 |          0 |       0.00 |
|          5 |          0 |       0.00 |
|          6 |          0 |       0.00 |
+------------+------------+------------+
6 rows
$ ./check_dice -r 1 | ../tools/csv_viewer -w 10
Dice Roll Results for 1 rolls of a 6-sided dice:
+------------+------------+------------+
| side       | count      | percentage |
+------------+------------+------------+
|          1 |          0 |       0.00 |
|          2 |          1 |     100.00 |
|          3 |          0 |       0.00 |
|          4 |          0 |       0.00 |
|          5 |          0 |       0.00 |
|          6 |          0 |       0.00 |
+------------+------------+------------+
6 rows
$ ./check_dice -r 1 | ../tools/csv_viewer -w 10
Dice Roll Results for 1 rolls of a 6-sided dice:
+------------+------------+------------+
| side       | count      | percentage |
+------------+------------+------------+
|          1 |          0 |       0.00 |
|          2 |          0 |       0.00 |
|          3 |          0 |       0.00 |
|          4 |          1 |     100.00 |
|          5 |          0 |       0.00 |
|          6 |          0 |       0.00 |
+------------+------------+------------+
6 rows
$ ./check_dice -r 1 | ../tools/csv_viewer -w 10
Dice Roll Results for 1 rolls of a 6-sided dice:
+------------+------------+------------+
| side       | count      | percentage |
+------------+------------+------------+
|          1 |          0 |       0.00 |
|          2 |          0 |       0.00 |
|          3 |          1 |     100.00 |
|          4 |          0 |       0.00 |
|          5 |          0 |       0.00 |
|          6 |          0 |       0.00 |
+------------+------------+------------+
6 rows
$ ./check_dice -r 1 | ../tools/csv_viewer -w 10
Dice Roll Results for 1 rolls of a 6-sided dice:
+------------+------------+------------+
| side       | count      | percentage |
+------------+------------+------------+
|          1 |          0 |       0.00 |
|          2 |          1 |     100.00 |
|          3 |          0 |       0.00 |
|          4 |          0 |       0.00 |
|          5 |          0 |       0.00 |
|          6 |          0 |       0.00 |
+------------+------------+------------+
6 rows
$ 
```

# References

[1] Wikipedia. (n.d.). *Gerolamo Cardano*. Retrieved November 27, 2026, from [https://en.wikipedia.org/wiki/Gerolamo_Cardano](https://en.wikipedia.org/wiki/Gerolamo_Cardano)

[2] Wikipedia. (n.d.). *Root mean square deviation*. Retrieved November 27, 2026, from [https://en.wikipedia.org/wiki/Root_mean_square_deviation](https://en.wikipedia.org/wiki/Root_mean_square_deviation)

