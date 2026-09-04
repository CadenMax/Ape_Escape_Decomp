#include "ctx.h"

typedef struct MyObj {
    s8 pad0[0x48];
    s16 unk48;
    s16 unk4A;
    s8 pad4C[0x8F - 0x4C];
    u8 unk8F;
    s8 pad90[0x94 - 0x90];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s8 pad9A[0xB4 - 0x9A];
    s32 unkB4;
    s8 padB8[0xBC - 0xB8];
    s16 unkBC;
    s16 unkBE;
    s16 unkC0;
} MyObj;

extern void func_8006D5C8(SVECTOR *);
extern s32 func_80058240(MyObj *, s32, s32, s32, s32, s32, s32);

void func_8013D000(MyObj *arg0) {
    SVECTOR sp20;
    u8 temp;

    temp = arg0->unk8F;
    if (temp != 0) {
        arg0->unk8F = temp + 1;
        arg0->unkBC += arg0->unk94;
        arg0->unkBE += arg0->unk96;
        arg0->unkC0 += arg0->unk98;
        sp20.vx = arg0->unkBC;
        sp20.vy = arg0->unkBE;
        sp20.vz = arg0->unkC0;
        func_8006D5C8(&sp20);
        arg0->unkB4 = func_80058240(arg0, 0x50, sp20.vx, sp20.vy, sp20.vz, arg0->unk48, arg0->unk4A);
        if (arg0->unk8F >= 0x33) {
            arg0->unk8F = 0;
        }
    }
}
