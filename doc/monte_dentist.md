# Signals and Noises
This is an exercise based on the story of the fictional dentist in Taleb's book[1]. The dentist is expected to earn an annual return of 15%. with a 10% volatility. Assuming normal distribution, here is a simulation of the possible scenarios of his activities:

```console
$ ./monte_dentist -h
Usage: ./monte_dentist [-n simulations] [-m mean_return] [-v volatility] [-t] [-u]
  -n simulations   Number of Monte Carlo simulations (default: 10000)
  -m mean_return   Mean annual return as percent (default: 15.0)
  -v volatility    Annual volatility as percent (default: 10.0)
  -t               Test mode: force PRNG fallback
  -u               Show user/permission information

Writes CSV (scale,positive_return_pct,noise_to_signal) to stdout; parameters and the one-sigma summary go to stderr.

Random Number Generator Priority:
  1. /dev/hwrng    - Hardware TRNG (true randomness)
  2. /dev/urandom  - Cryptographically secure PRNG
  3. rand()        - Standard PRNG fallback

For detailed RNG information, use: rng_info
$ ./monte_dentist -n 1000000 | ../tools/csv_viewer -w 15
Monte Carlo Simulation of Dentist's Investments
Annual expected return	: 15%
Annual volatility	: 10%
Number of paths		: 1000000

Probability of return within one standard deviation:
Lower bound: 5.00%
Upper bound: 25.00%
Probability: 68.30%
+-----------------+-----------------+-----------------+
| scale           | positive_ret... | noise_to_signal |
+-----------------+-----------------+-----------------+
| 1 year          |           93.34 |            0.67 |
| 1 month         |           66.73 |            2.31 |
| 1 day           |           53.76 |           10.58 |
| 1 hour          |           51.37 |           29.93 |
| 1 minute        |           50.21 |          231.86 |
| 1 second        |           50.01 |         1796.00 |
+-----------------+-----------------+-----------------+
6 rows
$ 
```

We repeatedly find a random value based on the normal distribution, bell-shaped, assumption, 68.30% of gains fall within the range of 5% and 25%, one standard deviation in statistics term.

There used to be some no-brainer investment strategies with annual rebalancing. If the dentist checks the balance once a year, 93.34% of chances the dentist finds positive returns. That is a pleasant sensation. But if he glances at the real-time market data, touted by most of brokerage companies, every minute, only 50.21% of the observations see positive result, that is, assuming 8 hours per day and 252 days per year, 60,734 pleasant minutes vs. 60,226 unpleasant minutes.

Even worse, if the investor examines the performance frequently, more likely mistakes would be made. Because when the scale is reduced, the noise is amplified: so-called noise-to-signal ratio. The ratio is about the magnitude. In this case, the signal is the expected return while the noise is the volatility. We calculate the expected return (mean) and volatility (standard deviation) from our resulted samples. When the performance is checked once a year, the signal level is 15% and the noise level is 10%. The ratio is about 0.67. The signal is bigger than the noise. When the checks are done every minute, the ratio becomes 231.86. The noise is much bigger than the signal. The signal is what we should pay attention to while the noise is what we should filter out. Unfortunately, when the noise is 231 times louder, it is very difficult to resist the urge to react. And it is expectable that we respond to things we should ignore.

## References

[1] Taleb, Nassim Nicholas. *Fooled by Randomness: The Hidden Role of Chance in Life and in the Markets*. Random House, 2001.
