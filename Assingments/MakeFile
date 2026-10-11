CC=gcc
CFLAGS=-g -Wall -Wextra
LIBS=-lm
TARGET=atc.exe
SOURCE=main.c list.c physics.c requests.c
HEADER=message.h list.h physics.h requests.h

.PHONY: all clean
all: $(TARGET)

$(TARGET): $(SOURCE) $(HEADER)
	$(CC) $(CFLAGS) -o $@ $(SOURCE) $(LIBS)

clean:
	$(RM) $(TARGET)
