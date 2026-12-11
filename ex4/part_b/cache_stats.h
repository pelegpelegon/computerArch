#ifndef CACHE_STATS_H
#define CACHE_STATS_H

double average_access_time(long hits, double hit_time, long misses,
                           float miss_penalty);
long estimated_total_time(long hits, double hit_time, long misses,
                          float miss_penalty);

#endif
