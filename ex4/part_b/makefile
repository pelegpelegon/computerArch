
CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Werror -m64
ASFLAGS = -m64 -mavx
LDFLAGS = -m64

.PHONY: all clean
all: cache_stats

cache_stats: part_b_main.o cache_stats.o
	$(CC) $(LDFLAGS) part_b_main.o cache_stats.o -o $@

part_b_main.o: part_b_main.c cache_stats.h
	$(CC) $(CFLAGS) -c part_b_main.c -o $@

cache_stats.o: cache_stats.s
	$(CC) $(ASFLAGS) -c cache_stats.s -o $@

clean:
	$(RM) part_b_main.o cache_stats.o cache_stats
