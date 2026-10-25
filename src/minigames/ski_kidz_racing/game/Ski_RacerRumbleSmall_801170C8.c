#include "ctx.h"
#include "skiracer.h"

extern void Ski_AddRumbleSmall_801236C8(s32 idx, s16 val);

void Ski_RacerRumbleSmall_801170C8(SkiRacer *racer, s16 idx, s16 val) {
    if (!(racer->flags & 0x100)) {
        Ski_AddRumbleSmall_801236C8(idx, val);
    }
}
