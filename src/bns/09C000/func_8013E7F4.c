#include "ctx.h"

typedef struct Unk8013E7F4 {
    char unk00[0x28];
    s32 unk28;
    char unk2C[0x9A - 0x2C];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
} Unk8013E7F4;

extern s32 D_800EC2C8;
extern s16 func_80056C78(Unk8013E7F4 *, s32, s32, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);

s32 func_8013E7F4(Unk8013E7F4 *arg0) {
    s32 ret;
    s16 t;

    t = func_80056C78(arg0, 0, 0, 0);
    ret = 0;
    if (D_800EC2C8 <= t) {
        if (D_800EC2C8 > arg0->unk28) {
            ret = Player_WithinXZ_80057114(arg0->unk9A, arg0->unk9E, 0x600) != 0;
        }
    }
    return ret;
}
