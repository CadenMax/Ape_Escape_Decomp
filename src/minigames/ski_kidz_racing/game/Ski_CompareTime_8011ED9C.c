#include "ctx.h"
#include "ski.h"

s16 Ski_CompareTime_8011ED9C(SkiTime *a, SkiTime *b) {
    if (a->seconds != b->seconds) {
        return a->seconds - b->seconds;
    }

    return a->ticks - b->ticks;
}
