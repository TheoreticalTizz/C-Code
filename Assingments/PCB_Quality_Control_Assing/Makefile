CC=gcc
CFLAGS=-g -Wall -Wextra
LIBS=-lm
TARGET=pcb_check
SOURCE=Main.c memory.c image.c templates.c components.c connections.c bitmap.c
HEADER=bitmap.h memory.h image.h templates.h components.h connections.h

.PHONY: all clean
all: $(TARGET)

$(TARGET): $(SOURCE) $(HEADER)
	$(CC) $(CFLAGS) -o $@ $(SOURCE) $(LIBS)

clean:
	$(RM) $(TARGET)
