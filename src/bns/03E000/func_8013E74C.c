#include "ctx.h"

typedef struct Unk8013E74C {
    char pad[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0xCB - 0x30];
    s8 unkCB;
} Unk8013E74C;

typedef struct UnkRet {
    char pad[0x8F];
    s8 unk8F;
} UnkRet;

extern UnkRet *func_80056BE4(s32, s32 *, s8);
extern u8 D_800E7860[];

void func_8013E74C(Unk8013E74C *arg0) {
    s32 sp[3];
    s32 i;

    sp[0] = arg0->unk24;
    sp[1] = arg0->unk28 - 0xAA;
    sp[2] = arg0->unk2C;
    func_80056BE4(0x1A, sp, arg0->unkCB)->unk8F = 0;
    for (i = 0; i < D_800E7860[1] - 1; i++) {
        sp[1] -= 0x118;
        func_80056BE4(0x1A, sp, arg0->unkCB)->unk8F = i + 1;
    }
}
