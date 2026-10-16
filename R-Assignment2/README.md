# MATH1062/MATH1005 Assignment 2 (R)

Due **18 Oct, 23:59**. Code goes in the Ed Jupyter file. Each `##### CELL` block = one cell. Screenshot each cell plus its output into the Word doc.

- `Q1_decryption.R`: one-sample t-test, CI and bootstrap-t (Q1 a–g)
- `Q2_parallel.R`: scatter plots, log transform, `lm` (Q2 a–d)

Uses only `tidyverse` plus base R functions from the course (`mean`, `sd`, `qt`, `sample`, `for`, `qqnorm`, `qqline`, `lm`, `coef`, `log`, `exp`). `set.seed(1062)` comes before the bootstrap.

## Things to check on Ed

1. **Data files.** `cypherTests.csv` (Q1; the Word doc calls it decryptionTests.csv, so use whatever name Ed shows) and `parallelProcessing.csv` (Q2: `GPUs_Allocated`, `Decryption_Time_Seconds`).
2. **Q1(e) "prediction interval".** The code gives the 95% **confidence interval** for μ, which is the one that matches the t-test.
3. **Q2(b) axes.** The question says GPUs on y and log time on x. The code uses GPUs on x so the line matches the model in part (c).
4. **Q2(d) units.** The question text says minutes, but the data column is `Decryption_Time_Seconds`, so use 35 directly. The slope is negative, so round **up**.

## Write-up templates (fill in the [ ] numbers)

**1(a)** There are [n] observations. The mean decryption time is [x̄] seconds.

**1(b)** Let μ be the true mean time (seconds) for Teddy's AI model to decrypt a standard cipher.
H₀: μ = 45 (the AI has the same mean decryption time as the standard software).
H₁: μ ≠ 45 (the AI's mean decryption time is different).

**1(c)** σ is unknown, so a z-test isn't appropriate. If the histogram is roughly symmetric and the Q-Q points lie close to the line: "the data are approximately normal, so a t-test is appropriate." If it's skewed or the Q-Q points curve away at the ends: "the data are not approximately normal, so a bootstrap is recommended."

**1(e)** The 95% CI is [L, U] seconds. 45 [is / is not] inside it, so we [do not reject / reject] H₀ at the 5% level. [There is / is no] evidence that the AI's mean decryption time differs from the standard software's 45 seconds.

**1(g)** The bootstrap p-value is [p]. Since p [< / ≥] 0.05, we [reject / do not reject] H₀. [Same context sentence as above.]

**2(a)** Decryption time decreases as the number of GPUs increases. The trend is non-linear: it drops steeply at first, then flattens (diminishing returns).

**2(c)** ln(Time) = [b0] + [b1] × GPUs, with time in seconds.

**2(d)** We need [b0] + [b1]·g < ln(35) = 3.5553. That gives g > [value], so at least [rounded up] GPUs are needed.
