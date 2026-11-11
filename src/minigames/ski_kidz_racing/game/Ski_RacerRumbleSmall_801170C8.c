#include "ctx.h"
#include "skiracer.h"
#include "ski.h"

void Ski_RacerRumbleSmall_801170C8(SkiRacer *racer, s16 idx, s16 val) {
    if (!(racer->flags & SKI_RACER_PUSH_IDLE)) {
        Ski_AddRumbleSmall_801236C8(idx, val);
    }
}
