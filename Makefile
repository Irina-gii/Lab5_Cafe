CC = gcc
CFLAGS = -Wall -Wextra -std=c11

all:
	$(CC) $(CFLAGS) main.c cafe.c -o cafe

clean:
	rm -f cafe