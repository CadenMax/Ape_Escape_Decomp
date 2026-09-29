#include "ctx.h"

typedef struct Obj801413AC {
    u8 unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Obj801413AC;

extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Obj_PlaySE_80055424(Obj801413AC *, s32);

void func_801413AC(Obj801413AC *arg0, s32 arg1) {
    if (Player_WithinXZ_80057114(arg0->unk24, arg0->unk2C, 0x400) != 0) {
        Obj_PlaySE_80055424(arg0, arg1);
    }
}
