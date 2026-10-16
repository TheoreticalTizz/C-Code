# MATH1062/MATH1005 Assignment 2 - Question 1: The Return of Agent Teddy
# Each "##### CELL" block = one Jupyter cell on Ed. Run top to bottom.

##### CELL 1: setup + read data ####################################
library(tidyverse)

# File name on Ed may be decryptionTests.csv (as in the Word doc) - use whatever Ed shows
decryption <- read.csv("cypherTests.csv")
head(decryption)          # check the column names (should include Decryption_Time)

##### CELL 2: Q1(a) number of observations and mean ################
n <- nrow(decryption)                        # number of observations (rows)
x_bar <- mean(decryption$Decryption_Time)    # sample mean decryption time (seconds)

n
round(x_bar, 4)

##### CELL 3: Q1(c) histogram + normal Q-Q plot ####################
# Histogram of decryption times (density scale)
ggplot(decryption, aes(x = Decryption_Time)) +
  geom_histogram(aes(y = after_stat(density)),
                 bins = 15,
                 fill = "steelblue",
                 color = "white") +
  labs(title = "Distribution of AI Decryption Times",
       x = "Decryption Time (seconds)",
       y = "Density") +
  theme_minimal()

# Normal Q-Q plot: points close to the line => roughly normal
qqnorm(decryption$Decryption_Time,
       main = "Normal Q-Q Plot of AI Decryption Times")
qqline(decryption$Decryption_Time, col = "red")

##### CELL 4: Q1(d) one-sample t-test statistic ####################
mu_0 <- 45                                   # null value: standard software mean (seconds)

s <- sd(decryption$Decryption_Time)          # sample sd (divides by n - 1)
se_hat <- s / sqrt(n)                        # estimated standard error of the mean
df <- n - 1                                  # degrees of freedom

t_obs <- (x_bar - mu_0) / se_hat             # observed t statistic
round(c(x_bar = x_bar, s = s, se_hat = se_hat, df = df, t_obs = t_obs), 4)

# Optional cross-check (t.test is covered in the course):
# t.test(decryption$Decryption_Time, mu = mu_0, alternative = "two.sided")

##### CELL 5: Q1(e) 95% interval ###################################
# NOTE: the question says "prediction interval". For testing a mean, the
# interval that matches the t-test is the 95% CONFIDENCE interval for mu,
# computed below. Check Ed if your course wants something different.
t_star <- qt(0.975, df = df)                 # 95% multiplier (two-sided)

ci_lower <- x_bar - t_star * se_hat
ci_upper <- x_bar + t_star * se_hat

round(c(t_star = t_star, lower = ci_lower, upper = ci_upper), 4)

# Decision: is 45 inside the interval?
(mu_0 >= ci_lower) & (mu_0 <= ci_upper)      # TRUE  -> do not reject H0
                                             # FALSE -> reject H0

##### CELL 6: Q1(f) 10,000 bootstrap-t statistics ##################
############# DO NOT EDIT BETWEEN THESE "#" Lines #############
set.seed(1062)
##############################################################

Nsim <- 10000
t_stars <- numeric(Nsim)                     # storage for bootstrap-t statistics

for (i in 1:Nsim) {
  # resample the data with replacement, same size as the original sample
  bootstrap_sample <- sample(decryption$Decryption_Time,
                             size = n,
                             replace = TRUE)

  bootstrap_mean <- mean(bootstrap_sample)
  bootstrap_se <- sd(bootstrap_sample) / sqrt(n)

  # centred on the original sample mean (x_bar), as in lectures
  t_stars[i] <- (bootstrap_mean - x_bar) / bootstrap_se
}

# Histogram of the 10,000 bootstrap-t statistics
boot_results <- data.frame(t_star = t_stars)

ggplot(boot_results, aes(x = t_star)) +
  geom_histogram(aes(y = after_stat(density)),
                 bins = 30,
                 fill = "steelblue",
                 color = "white") +
  geom_vline(xintercept = t_obs, color = "red", linetype = "dashed") +   # observed t
  labs(title = "Distribution of 10,000 Bootstrap-t Statistics",
       x = "Bootstrap-t Statistic",
       y = "Density") +
  theme_minimal()

##### CELL 7: Q1(g) bootstrap p-value ##############################
# Two-sided: proportion of bootstrap-t statistics at least as extreme
# (in either direction) as the observed t statistic.
p_value_boot <- mean(abs(t_stars) >= abs(t_obs))
round(p_value_boot, 4)

p_value_boot < 0.05                          # TRUE -> reject H0 at the 5% level
