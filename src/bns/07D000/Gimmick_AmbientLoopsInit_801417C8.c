#include "ctx.h"

typedef struct Unk801417C8 {
    u8 unk00[0x14];
    s16 unk14;
    s16 unk16;
} Unk801417C8;

s32 Gimmick_AmbientLoopsInit_801417C8(Unk801417C8 *arg0) {
    arg0->unk16 = -1;
    arg0->unk14 = -1;
    return 0;
}
