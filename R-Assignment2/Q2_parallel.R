# MATH1062/MATH1005 Assignment 2 - Question 2: Hardware Testing
# Each "##### CELL" block = one Jupyter cell on Ed. Run top to bottom.
#
# NOTE: the data columns are GPUs_Allocated and Decryption_Time_Seconds.
# The time is recorded in SECONDS (the column name says so), even though the
# question text says minutes.

##### CELL 1: setup + read data ####################################
library(tidyverse)

# Provided by Ed (DO NOT EDIT): loads the data as parallelProcessing
parallelProcessing = read.csv("parallelProcessing.csv")
str(parallelProcessing)

##### CELL 2: Q2(a) scatter plot: GPUs vs decryption time ##########
ggplot(parallelProcessing, aes(x = GPUs_Allocated, y = Decryption_Time_Seconds)) +
  geom_point(color = "steelblue", size = 2) +
  labs(title = "Decryption Time of Class-S Ciphers by Number of GPUs",
       x = "Number of GPUs Allocated",
       y = "Decryption Time (seconds)") +
  theme_minimal()

##### CELL 3: Q2(b) log-transformed scatter plot + regression line #
parallelProcessing$log_time <- log(parallelProcessing$Decryption_Time_Seconds)   # natural log

# GPUs on the x-axis so the line matches the model in part (c)
# (the question text swaps the axes; see README)
ggplot(parallelProcessing, aes(x = GPUs_Allocated, y = log_time)) +
  geom_point(color = "steelblue", size = 2) +
  geom_smooth(method = "lm", se = FALSE, color = "red") +      # least-squares line
  labs(title = "Log Decryption Time of Class-S Ciphers by Number of GPUs",
       x = "Number of GPUs Allocated",
       y = "ln(Decryption Time in seconds)") +
  theme_minimal()

##### CELL 4: Q2(c) linear model ###################################
model <- lm(log_time ~ GPUs_Allocated, data = parallelProcessing)
model                      # prints the intercept and slope

b0 <- coef(model)[1]       # intercept
b1 <- coef(model)[2]       # slope (change in log time per extra GPU)
round(c(intercept = unname(b0), slope = unname(b1)), 4)

##### CELL 5: Q2(d) GPUs needed for time < 35 seconds ##############
# Time is recorded in SECONDS (Decryption_Time_Seconds), so no conversion needed.
target_time <- 35                            # seconds
log_target <- log(target_time)

# Solve  b0 + b1 * GPUs = log(35)  for GPUs
gpus_needed <- (log_target - b0) / b1
round(unname(gpus_needed), 4)                # round UP to the next whole GPU by hand

# Check: predicted time (seconds) either side of the cut-off
unname(exp(b0 + b1 * 28))                    # 28 GPUs -> predicted time just ABOVE 35 s
unname(exp(b0 + b1 * 29))                    # 29 GPUs -> predicted time BELOW 35 s
