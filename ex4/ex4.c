/* 333135440 Peleg Sacher */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned char uchar;


typedef struct cache_line_s {
 uchar valid;
 uchar frequency;
 long int tag;
 uchar* block;
} cache_line_t;


typedef struct cache_s {
 uchar s;
 uchar t;
 uchar b;
 uchar E;
 cache_line_t** cache;
} cache_t;


cache_t initialize_cache(uchar s, uchar t, uchar b, uchar E);
uchar read_byte(cache_t cache, uchar* start, long int off);
void write_byte(cache_t cache, uchar* start, long int off, uchar new);
void print_cache(cache_t cache);
void minFrequency(int* minFreq, int freq, int index);


cache_t initialize_cache(uchar s, uchar t, uchar b, uchar E) {
    int numSets = 1 << s; // 2 ^ s
    int blockSize = 1 << b; // 2 ^ b


    cache_t cacheT;
    cacheT.s = s;
    cacheT.t = t;
    cacheT.b = b;
    cacheT.E = E;
    cacheT.cache = calloc(numSets, sizeof(cache_line_t*));

    // initializes cache blocks
    for (int i = 0; i < numSets; i++) {
        cacheT.cache[i] = calloc(E, sizeof(cache_line_t));
        for (int j = 0; j < E; j++) {
            cacheT.cache[i][j].block = (uchar*) calloc(1, blockSize);
        }
    }
    return cacheT;
}

void minFrequency(int* minFreq, int freq, int index) {
    if (minFreq[0] == -1) {
        minFreq[0] = freq;
        minFreq[1] = index;
        return;
    }

    if (freq < minFreq[0]) {
        minFreq[0] = freq;
        minFreq[1] = index;
    }
}



uchar read_byte(cache_t cache, uchar* start, long int off) {

    // getting the set index tag and offset from start[off]
    long int offset = off & ((1UL << cache.b) - 1);
    long int setIndex = (off >> cache.b) & ((1UL << cache.s) - 1);
    long int tag = (off >> (cache.s + cache.b)) & ((1UL << cache.t) - 1);

    /*
        going through the set to find the tag
        at the same time finds a free line or line to remove
        incase its a miss
    */
    cache_line_t* set = cache.cache[setIndex];
    int minFreq[2] = {-1, -1}; // [min frequency, min frequency's index]
    int minFreeIndex = -1;
    for (int i = 0; i < cache.E; i++) {
        if (set[i].valid) {

            // cache hit
            if (set[i].tag == tag) {
                set[i].frequency++;
                return set[i].block[offset];
            }

            minFrequency(minFreq, set[i].frequency, i);
            continue;
        }
        if (minFreeIndex == -1) {
            minFreeIndex = i;
        }
    }

    /*
        in case its a miss updates the first free line,
        if there isn't the first minimal value frequency
     */
    int index = (minFreeIndex != -1)? minFreeIndex : minFreq[1];
    memcpy(set[index].block, start + (off - offset), 1 << cache.b);
    set[index].tag = tag;
    set[index].frequency = 1;
    set[index].valid = 1;
    return set[index].block[offset];

}


void write_byte(cache_t cache, uchar* start, long int off, uchar new) {
    
    // getting the set index tag and offset from start[off]
    long int offset = off & ((1UL << cache.b) - 1);
    long int setIndex = (off >> cache.b) & ((1UL << cache.s) - 1);
    long int tag = (off >> (cache.s + cache.b)) & ((1UL << cache.t) - 1);

    /*
        going through the set to find the tag
        at the same time finds a free line or line to remove
        incase its a miss
    */
    cache_line_t* set = cache.cache[setIndex];
    int minFreq[2] = {-1, -1}; // [min frequency, min frequency's index]
    int minFreeIndex = -1;
    for (int i = 0; i < cache.E; i++) {
        if (set[i].valid) {

            // cache hit
            if (set[i].tag == tag) {     
                set[i].frequency++;
                set[i].block[offset] = new;
                start[off] = new;
                return;
            }

            // finds the minimum frequency incase of a miss
            minFrequency(minFreq, set[i].frequency, i);
            continue;
        }
        if (minFreeIndex == -1) {
            minFreeIndex = i;
        }
    }

    /*
        in case its a miss updates the first free line,
        if there isn't the first minimal value frequency
     */
    int index = (minFreeIndex != -1)? minFreeIndex : minFreq[1];
    memcpy(set[index].block, start + (off - offset), 1 << cache.b);
    set[index].tag = tag;
    set[index].frequency = 1;
    set[index].valid = 1;
    
    // writes "new"
    set[index].block[offset] = new;
    start[off] = new;
}


void print_cache(cache_t cache) {
 int S = 1 << cache.s;
 int B = 1 << cache.b;
 for (int i = 0; i < S; i++) {
 printf("Set %d\n", i);
 for (int j = 0; j < cache.E; j++) {
 printf("%1d %d 0x%0*lx ", cache.cache[i][j].valid,
 cache.cache[i][j].frequency, cache.t, cache.cache[i][j].tag);
 for (int k = 0; k < B; k++) {
 printf("%02x ", cache.cache[i][j].block[k]);
 }
 puts("");
 }
 }
}


int main() {
 int n;
 printf("Size of data: ");
 scanf("%d", &n);
 uchar *mem = malloc(n);
 printf("Input data >> ");
 for (int i = 0; i < n; i++) {
 scanf("%hhd", mem + i);
 }
 int s, t, b, E;
 printf("s t b E: ");
 scanf("%d %d %d %d", &s, &t, &b, &E);

 cache_t cache = initialize_cache(s, t, b, E);
 while (1) {
 scanf("%d", &n);
 if (n < 0) break;
 read_byte(cache, mem, n);
 }
 puts("");
 print_cache(cache);
 free(mem);
}
