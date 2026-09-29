#include "ctx.h"

typedef struct Unk80140168 {
    char unk0[0x28];
    s32 unk28;
    char unk2C[0x6E];
    s16 unk9A;
    char unk9C[2];
    s16 unk9E;
} Unk80140168;

extern s32 D_800EC2C8;
extern s16 func_80056C78(Unk80140168 *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 Player_WithinXZ_80057114(s32 arg0, s32 arg1, s32 arg2);

s32 func_80140168(Unk80140168 *arg0) {
    s16 tmp;
    s32 lim;
    s32 ret;

    tmp = func_80056C78(arg0, 0, 0, 0);
    lim = D_800EC2C8;
    ret = 0;
    if ((tmp >= lim) && (arg0->unk28 < lim)) {
        ret = Player_WithinXZ_80057114(arg0->unk9A, arg0->unk9E, 0x600) != 0;
    }
    return ret;
}
