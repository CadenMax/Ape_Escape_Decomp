#include "ctx.h"
#include "skiracer.h"

void Ski_AddRumbleLarge_80123688(s16, s16);

void Ski_RacerRumbleLarge_8011708C(SkiRacer *racer, s16 arg1, s16 arg2) {
    if (!(racer->flags & 0x100)) {
        Ski_AddRumbleLarge_80123688(arg1, arg2);
    }
}
