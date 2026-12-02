# Active Management

## The fine print
*"...past performance is no guarantee of future results..."*

## The arithmetic of active management

In term of the return per dollar[1]:

**The market return = Returns on the passive and active segments of the market**

The passive investors have the same return as the market before cost by definition. Thus, the active investors must have the same return as the market.

In general, the active investors' extra gain, over the whole market, is by nature, zero. Minus the fees, usually high, it is less than the market average.

The star fund managers gain at the expense of the other fund managers.

## Active manager is a tough job

In S&P's U.S. Persistence Scorecard Year-End 2025 [2], only 4.5% of all large-cap equity funds remain in the top half over a five-year period.

```text

Percentage of Funds Remaining in the Top Half:

-------------------+---------------------+----------+----------+---------+-----------
Fund Category      | Fund Count at Start |          |          |         |          
                   |  (December 2021).   | 2022 (%) | 2023 (%) | 024 (%) | 2025 (%) 
-------------------+---------------------+----------+----------+---------+-----------
All Domestic Funds |                1,010|     66.44|     18   |    10.40|      7.92
-------------------+---------------------+----------+----------+---------+-----------
All Large-Cap Funds|                  334|     58.68|      6.89|     5.09|      4.49
-------------------+---------------------+----------+----------+---------+-----------
All Mid-Cap Funds. |                  122|     83.61|     20.49|    10.66|      8.20
-------------------+---------------------+----------+----------+---------+-----------
All Small-Cap Funds|                  246|     77.64|     36.59|    13.41|      9.76
-------------------+---------------------+----------+----------+---------+-----------
All Multi-Cap Funds|                  244|     61.07|     15.57|    11.07|      6.56
-------------------+---------------------+----------+----------+---------+-----------

```

Given a completely random selection, it is $$\frac{1}{2}\times\frac{1}{2}\times\frac{1}{2}\times\frac{1}{2} = \%6.25$$ 

In 1973, Professor Malkiel claimed in his book[4]:

```text
A blindfolded monkey throwing darts at the stock listings could select a portfolio that would do just as well as one selected by experts.
```

# A simulation
Let the excessive gains of active funds over the market average as follows:

$$ \text{Excessive gains} = \text{Skill} + \text{Luck} $$

And both variables, skill and luck, are normally distributed.

Following the statistic of S&P's U.S. Persistence Scoreboard, we pick the the top half of the samples in the first year, as the fund managers citing their performances in the past year. Then we track the "outstanding" players's performances in four consecutive years in which each has a reset value for the luck and initially set value for the skill.

```console
$ ./active_fund_sim -h
Usage: ./active_fund_sim [-m skill_mean] [-s skill_stddev] [-l luck_mean] [-L luck_stddev]
$ ./active_fund_sim | ../tools/csv_viewer -w 15
Simulation Parameters:
Number of Funds: 1010
Number of Years: 5
Skill Mean: 0.000000
Skill Std Dev: 0.012500
Luck Mean: 0.000000
Luck Std Dev: 0.100000
+-----------------+-----------------+
| year            | remaining_funds |
+-----------------+-----------------+
|               1 |             505 |
|               2 |             239 |
|               3 |             120 |
|               4 |              64 |
|               5 |              37 |
+-----------------+-----------------+
5 rows
$ ./active_fund_sim 2>/dev/null | ../tools/csv_viewer -w 15
+-----------------+-----------------+
| year            | remaining_funds |
+-----------------+-----------------+
|               1 |             505 |
|               2 |             252 |
|               3 |             134 |
|               4 |              64 |
|               5 |              26 |
+-----------------+-----------------+
5 rows
$ ./active_fund_sim 2>/dev/null | ../tools/csv_viewer -w 15
+-----------------+-----------------+
| year            | remaining_funds |
+-----------------+-----------------+
|               1 |             505 |
|               2 |             252 |
|               3 |             126 |
|               4 |              70 |
|               5 |              34 |
+-----------------+-----------------+
5 rows
$ ./active_fund_sim 2>/dev/null | ../tools/csv_viewer -w 15
+-----------------+-----------------+
| year            | remaining_funds |
+-----------------+-----------------+
|               1 |             505 |
|               2 |             240 |
|               3 |             113 |
|               4 |              59 |
|               5 |              30 |
+-----------------+-----------------+
5 rows
$ ./active_fund_sim 2>/dev/null | ../tools/csv_viewer -w 15
+-----------------+-----------------+
| year            | remaining_funds |
+-----------------+-----------------+
|               1 |             505 |
|               2 |             247 |
|               3 |             136 |
|               4 |              69 |
|               5 |              41 |
+-----------------+-----------------+
5 rows
$ 
```

The modeling is as follows:
- $\text{Skill} \sim N(0, \sigma^2)$
- $\text{Luck} \sim N(0, \sigma^2)$

I took Farm and French's 2010 paper[3] in which it found the skill's distribution was symmetric about zero and with standard deviation of 1.25% (gross).

The setup in the demonstrations above is arbitrary only that the consensus is that luck dominates the skill factor.

The limited trials are not statistical sound, however, it underscores in the reality the very fact: 

"*...past performance is no guarantee of future results...*."

## Star fund managers
Taleb[5] gives a scenario that among infinite number of monkeys hitting on typewriters, one of them would create exact *Iliad*. He uses that example to contrast the claims of star fund managers: 

"... Because it all depends on two factors: The randomness content of his profession and the number of monkeys in operation."

## The final boss
Furthermore, the fees kill, hands down, the thin excessive gains if any. That is how Warren Buffett won his famous million-dollar bet[6]:

*"Performance comes, performance goes. Fees never falter."*

## Reference
[1] Sharpe, W. F. (1991). The Arithmetic of Active Management. *The Financial Analysts Journal*, 47(1), 7-9.

[2] S&P Dow Jones Indices. (2026). *U.S. Persistence Scorecard Year-End 2025*. SPIVA Research. https://www.spglobal.com/spdji/en/spiva/article/us-persistence-scorecard/

[3] Fama, E. F., & French, K. R. (2010). Luck versus Skill in the Cross-Section of Mutual Fund Returns. *The Journal of Finance*, 65(5), 1915-1947.

[4] Malkiel, B. G. (2023). *A Random Walk Down Wall Street: The Best Investment Guide That Money Can Buy (13th ed.)*. W. W. Norton & Company.

[5] Taleb, Nassim Nicholas. *Fooled by Randomness: The Hidden Role of Chance in Life and in the Markets*. Random House, 2001.

[6] Buffett, Warren E. (2018, February 24). *Chairman's Letter to the Shareholders of Berkshire Hathaway Inc.* Berkshire Hathaway Inc.
