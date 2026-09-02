#include "ctx.h"

typedef struct Unk8013F790 {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2E[0x60 - 0x2E];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x80 - 0x66];
    u8 unk80;
    u8 pad81[0xB8 - 0x81];
    s32 unkB8;
    u8 padBC[0xDE - 0xBC];
    u8 unkDE;
} Unk8013F790;

extern s32 func_8005830C(Unk8013F790 *, s32);
extern s32 func_80058240(Unk8013F790 *, s32, s32, s32, s32, s32, s32);

void func_8013F790(Unk8013F790 *arg0) {
    u8 temp;

    if (arg0->unk80 == 3) {
        return;
    }
    temp = arg0->unkDE;
    if (temp != 0) {
        arg0->unkDE = temp - 1;
        return;
    }
    if (func_8005830C(arg0, 1) == 6) {
        arg0->unkDE = 0xA;
        return;
    }
    arg0->unkB8 = func_80058240(arg0, 0x96,
        (s16)(arg0->unk24 + ((arg0->unk60 * 25) >> 9)),
        (s16)(arg0->unk28 - 0xBE),
        (s16)(arg0->unk2C + ((arg0->unk64 * 25) >> 9)),
        0, 0x100);
}
