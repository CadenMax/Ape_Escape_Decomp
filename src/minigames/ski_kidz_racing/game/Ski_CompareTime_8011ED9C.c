#include "ctx.h"

typedef struct {
    s16 seconds;                        // time seconds, compared first
    s16 ticks;                          // 1/1600 s, compared second
} Pair;

s16 Ski_CompareTime_8011ED9C(Pair *a, Pair *b) {
    if (a->seconds != b->seconds) {
        return a->seconds - b->seconds;
    }

    return a->ticks - b->ticks;
}
