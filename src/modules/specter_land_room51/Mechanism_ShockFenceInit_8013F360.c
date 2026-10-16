#include "ctx.h"

typedef struct Unk8013F360 {
    u8 unk00[0x16];
    s16 loopSE;                         // looping SE 0x66 handle, -1 = none
} Unk8013F360;

s32 Mechanism_ShockFenceInit_8013F360(Unk8013F360 *self) {
    self->loopSE = -1;
    return 0;
}
