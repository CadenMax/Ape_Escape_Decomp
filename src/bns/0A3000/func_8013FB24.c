#include "ctx.h"

typedef struct Obj {
    char pad0[0x24];
    s16 unk24;
    s16 unk26;
    u16 unk28;
    s16 unk2A;
    s16 unk2C;
    char pad2E[0x80 - 0x2E];
    u8 unk80;
    char pad81[0xB8 - 0x81];
    s32 unkB8;
    char padBC[0xC8 - 0xBC];
    u8 unkC8;
    char padC9[0xDE - 0xC9];
    u8 unkDE;
} Obj;

extern s32 func_8005830C(Obj *, s32);
extern s32 func_80058240(Obj *, s32, s32, s32, s32, s32, s32);

void func_8013FB24(Obj *arg0) {
    u8 temp_v0;
    u8 temp_v1;

    if (arg0->unkC8 == 0) {
        return;
    }
    temp_v1 = arg0->unk80;
    if (temp_v1 == 0xC) {
        return;
    }
    if (temp_v1 == 0xD) {
        return;
    }
    temp_v0 = arg0->unkDE;
    if (temp_v0 != 0) {
        arg0->unkDE = temp_v0 - 1;
        return;
    }
    if (func_8005830C(arg0, 1) == 6) {
        arg0->unkDE = 0xA;
        return;
    }
    arg0->unkB8 = func_80058240(arg0, 0x118, arg0->unk24, (s16)(arg0->unk28 - 0xC8), arg0->unk2C, 0, 0x100);
}
