#include <stdio.h>

#include "cache_stats.h"
/* compile-time check that your machine uses a 64-bit long. */
_Static_assert(sizeof(long) == 8, "This assignment requires a 64-bit long.");

int main(void) {
    long hits, misses;
    double hit_time;
    float miss_penalty;

    scanf("%ld %lf %ld %f", &hits, &hit_time, &misses, &miss_penalty);

    printf("Average access time: %.17g\n",
           average_access_time(hits, hit_time, misses, miss_penalty));
    printf("Estimated total time: %ld\n",
           estimated_total_time(hits, hit_time, misses, miss_penalty));
    return 0;
}
