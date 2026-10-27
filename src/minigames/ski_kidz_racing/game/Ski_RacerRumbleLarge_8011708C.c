#include "ctx.h"
#include "skiracer.h"
#include "ski.h"

void Ski_RacerRumbleLarge_8011708C(SkiRacer *racer, s16 idx, s16 val) {
    if (!(racer->flags & 0x100)) {
        Ski_AddRumbleLarge_80123688(idx, val);
    }
}
