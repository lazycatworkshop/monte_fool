# Russian Roulette

"
For Leibniz, God's mind included an infinity of possible worlds, of which he selected just one. [1]
" 

## A gamble

"Imagine an eccentric (and bored) tycoon offering you $10 million to play Russian roulette, i.e., to put a revolver containing one bullet in the six available chambers to your head and pull the trigger. " [1]

```console
$ ./russian_roulette 
Number of trials must be a positive integer.
Usage: ./russian_roulette -t <number_of_trials>
  -t trials    Number of simulation trials (must be positive)
  -h           Show this help

Each trial pulls the trigger, re-spinning every time, until the player dies.
Writes CSV (trial,survived) to stdout.
$ ./russian_roulette -t 1 | ../tools/csv_viewer -w 10
Total Trials: 1
+------------+------------+
| trial      | survived   |
+------------+------------+
|          1 |          5 |
+------------+------------+
1 row
```

In the example above, the player pulled the trigger and won $10 million. He kept playing and won $50 million until he lost his life at the 6th attempt. People would think less than 5 trials are a safe bet.

```console
$ ./russian_roulette -t 1 | ../tools/csv_viewer -w 10
Total Trials: 1
+------------+------------+
| trial      | survived   |
+------------+------------+
|          1 |         12 |
+------------+------------+
1 row
```

The second person would take $50 million home if he stuck to the previous assessment.

```console
$ ./russian_roulette -t 1 | ../tools/csv_viewer -w 10
Total Trials: 1
+------------+------------+
| trial      | survived   |
+------------+------------+
|          1 |          1 |
+------------+------------+
1 row
```

Then the third person was killed at the second attempt puzzling the other people.

## The statistics

```console
$ ./russian_roulette -t 1000000 | ../tools/get_stats -c survived
Total Trials: 1000000
Max: 73.000000
Min: 0.000000
Mean: 4.993666
Standard Deviation: 5.461406
Median: 3.000000
Lower Bound (1 Sigma): -0.467740
Upper Bound (1 Sigma): 10.455072
Probability within 1 Sigma: 0.865630 (86.56%)
$ 
```

If one million people try this game, many of them are expected to be killed in less than three trigger pulls. And the standard deviation is greater than the mean which indicates the significant risk of losing life when they pull the trigger the first time.

## Possible world

Human beings tend to see only the outcome without taking the other possibilities into account. Rarely do successful people thank their luck.

Russian roulette has only six chambers in which the one sixth of risk is obvious. In reality, there are more chambers making the risk inconceivable. People would start to ignore the risk after several successful runs.

## History 
History is hindsight written in stone and does not see the events that were not recorded anywhere.

## References

[1] Taleb, Nassim Nicholas. *Fooled by Randomness: The Hidden Role of Chance in Life and in the Markets*. Random House, 2004.
[2] [Survivorship Bias - Wikipedia](https://en.wikipedia.org/wiki/Survivorship_bias)

## Complete Listing

```console
$ ./russian_roulette 
Number of trials must be a positive integer.
Usage: ./russian_roulette -t <number_of_trials>
  -t trials    Number of simulation trials (must be positive)
  -h           Show this help

Each trial pulls the trigger, re-spinning every time, until the player dies.
Writes CSV (trial,survived) to stdout.
$ ./russian_roulette -t 1 | ../tools/csv_viewer -w 10
Total Trials: 1
+------------+------------+
| trial      | survived   |
+------------+------------+
|          1 |          5 |
+------------+------------+
1 row
$ ./russian_roulette -t 1 | ../tools/csv_viewer -w 10
Total Trials: 1
+------------+------------+
| trial      | survived   |
+------------+------------+
|          1 |         12 |
+------------+------------+
1 row
$ ./russian_roulette -t 1 | ../tools/csv_viewer -w 10
Total Trials: 1
+------------+------------+
| trial      | survived   |
+------------+------------+
|          1 |          1 |
+------------+------------+
1 row
$ ./russian_roulette -t 1000000 | ../tools/get_stats -c survived
Total Trials: 1000000
Max: 73.000000
Min: 0.000000
Mean: 4.993666
Standard Deviation: 5.461406
Median: 3.000000
Lower Bound (1 Sigma): -0.467740
Upper Bound (1 Sigma): 10.455072
Probability within 1 Sigma: 0.865630 (86.56%)
$ 
```
