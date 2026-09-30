#include "ctx.h"

void Ski_AddRumbleSmall_801236C8(s16, s16);

void Ski_RacerRumbleSmall_801170C8(u8 *racer, s16 arg1, s16 arg2) {
    if (!(*(u16 *)(racer + 0x34) & 0x100)) {
        Ski_AddRumbleSmall_801236C8(arg1, arg2);
    }
}
