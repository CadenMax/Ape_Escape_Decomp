#include "ctx.h"

typedef struct Unk8013F360 {
    u8 unk00[0x16];
    s16 unk16;
} Unk8013F360;

s32 Gimmick_ShockFenceInit_8013F360(Unk8013F360 *self) {
    self->unk16 = -1;
    return 0;
}
