# MATH1062/MATH1005 Assignment 2 - Question 2: Hardware Testing
# Each "##### CELL" block = one Jupyter cell on Ed. Run top to bottom.
#
# !! CHECK COLUMN NAMES FIRST !!  This file assumes the columns are called
# GPUs and Decryption_Time. Run head() / names() in cell 1, and if they are
# different, use Find & Replace on GPUs / Decryption_Time below.

##### CELL 1: setup + read data ####################################
library(tidyverse)

parallel_data <- read.csv("parallelProcessing.csv")
head(parallel_data)
names(parallel_data)

##### CELL 2: Q2(a) scatter plot: GPUs vs decryption time ##########
ggplot(parallel_data, aes(x = GPUs, y = Decryption_Time)) +
  geom_point(color = "steelblue", size = 2) +
  labs(title = "Decryption Time of Class-S Ciphers by Number of GPUs",
       x = "Number of GPUs Allocated",
       y = "Decryption Time (minutes)") +
  theme_minimal()

##### CELL 3: Q2(b) log-transformed scatter plot + regression line #
parallel_data$log_time <- log(parallel_data$Decryption_Time)   # natural log

# GPUs on the x-axis so the line matches the model in part (c)
# (the question text swaps the axes; see README)
ggplot(parallel_data, aes(x = GPUs, y = log_time)) +
  geom_point(color = "steelblue", size = 2) +
  geom_smooth(method = "lm", se = FALSE, color = "red") +      # least-squares line
  labs(title = "Log Decryption Time of Class-S Ciphers by Number of GPUs",
       x = "Number of GPUs Allocated",
       y = "ln(Decryption Time in minutes)") +
  theme_minimal()

##### CELL 4: Q2(c) linear model ###################################
model <- lm(log_time ~ GPUs, data = parallel_data)
model                      # prints the intercept and slope

b0 <- coef(model)[1]       # intercept
b1 <- coef(model)[2]       # slope (change in log time per extra GPU)
round(c(intercept = unname(b0), slope = unname(b1)), 4)

##### CELL 5: Q2(d) GPUs needed for time < 35 seconds ##############
# Time is recorded in MINUTES, so convert 35 seconds to minutes first.
target_time <- 35 / 60                       # 0.5833 minutes
log_target <- log(target_time)

# Solve  b0 + b1 * GPUs = log(target)  for GPUs
gpus_needed <- (log_target - b0) / b1
round(unname(gpus_needed), 4)                # round UP to the next whole GPU by hand

# Check: predicted time (minutes) at the rounded-up number of GPUs
# Replace 0 below with your rounded-up answer, e.g. 38
g <- 0
exp(b0 + b1 * g)                             # should be below 0.5833 minutes
