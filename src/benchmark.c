
#include <time.h>

#include "benchmark.h"
 
double get_time_ms(void) {

    struct timespec ts;

    clock_gettime(CLOCK_MONOTONIC, &ts);
 
    return (double) ts.tv_sec * 1000.0 + (double) ts.tv_nsec / 1000000.0;

}

