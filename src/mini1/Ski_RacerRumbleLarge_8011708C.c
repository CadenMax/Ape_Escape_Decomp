#include "ctx.h"

void Ski_AddRumbleLarge_80123688(s16, s16);

void Ski_RacerRumbleLarge_8011708C(u8 *racer, s16 arg1, s16 arg2) {
    if (!(*(u16 *)(racer + 0x34) & 0x100)) {
        Ski_AddRumbleLarge_80123688(arg1, arg2);
    }
}
