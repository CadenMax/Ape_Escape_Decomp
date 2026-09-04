#include "ctx.h"

typedef struct Unk8013EB7C_Sub {
    u16 unk0;
    u16 unk2;
} Unk8013EB7C_Sub;

typedef struct Unk8013EB7C {
    u8 pad0[0x24];
    u16 unk24;
    u8 pad26[0x2C - 0x26];
    u16 unk2C;
    u8 pad2E[0x74 - 0x2E];
    Unk8013EB7C_Sub *unk74;
} Unk8013EB7C;

extern void func_8006AC50(u16 *arg0, s32 arg1, s32 arg2);

void func_8013EB7C(Unk8013EB7C *arg0, s32 arg1) {
    u16 sp[3];
    Unk8013EB7C_Sub *sub;

    sub = arg0->unk74;
    sp[0] = arg0->unk24;
    sp[1] = sub->unk2 + 0xF0;
    sp[2] = arg0->unk2C;
    func_8006AC50(sp, 2, arg1 != 0);
}
