#include "ctx.h"

typedef struct Thing {
    u8 pad0[0x24];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0x60 - 0x2E];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} Thing;

extern u16 D_800AE9D0;
extern u8 D_8013F1C0[];

extern void func_800702E4(SVECTOR *, u8 *, s32, s32, s32);

void func_8013D000(Thing *arg0) {
    SVECTOR sp18;
    u16 temp;

    temp = (D_800AE9D0 * 5) + 1;
    D_800AE9D0 = temp;
    if (((temp >> 8) & 0x3F) == 0) {
        sp18.vx = arg0->unk24 - ((arg0->unk60 * 25) >> 9);
        sp18.vy = arg0->unk28;
        sp18.vz = arg0->unk2C - ((arg0->unk64 * 25) >> 9);
        func_800702E4(&sp18, D_8013F1C0, 1, 0, 0);
    }
}
