CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Werror -m64
SRC = your_file.c

all: cache

cache: ex4.c
	$(CC) $(CFLAGS) -o cache ex4.c

clean:
	rm -f cache