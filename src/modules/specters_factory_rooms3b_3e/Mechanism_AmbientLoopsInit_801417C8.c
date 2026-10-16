#include "ctx.h"

typedef struct Unk801417C8 {
    u8 unk00[0x14];
    s16 loopSE7C;                       // Sound_PlayLooped handle of the SE 0x7C loop, -1 = none
    s16 loopSEB0;                       // Sound_PlayLooped handle of the SE 0xB0 loop, -1 = none
} Unk801417C8;

s32 Mechanism_AmbientLoopsInit_801417C8(Unk801417C8 *e) {
    e->loopSEB0 = -1;
    e->loopSE7C = -1;
    return 0;
}
