CC=gcc
CFLAGS=-g -Wall -Wextra
LIBS=-lm
TARGET=pcb_check
SOURCE=Main.c SubFunctions.c bitmap.c
HEADER=bitmap.h SubFunctions.h

.PHONY: all clean
all: $(TARGET)

$(TARGET): $(SOURCE) $(HEADER)
	$(CC) $(CFLAGS) -o $@ $(SOURCE) $(LIBS)

clean:
	$(RM) $(TARGET)
