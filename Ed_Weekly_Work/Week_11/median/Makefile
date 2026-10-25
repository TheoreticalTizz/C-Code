CC = gcc
CFLAGS = -Wall -Wextra -std=c11

median: main.o median.o user_io.o
	$(CC) $(CFLAGS) -o $@ $^

main.o: main.c median.h user_io.h
median.o: median.c median.h
user_io.o: user_io.c user_io.h

clean:
	rm -f median *.o
