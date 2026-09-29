#include "ctx.h"

typedef struct Obj {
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
} Obj;

extern u16 D_800AE9D0;
extern void Effect_Spawn_80069918(s32, SVECTOR *);

void func_80140A70(Obj *arg0, s32 arg1) {
    SVECTOR sp10;
    s32 dx;
    s32 dz;

    dx = ((arg0->unk60 * 25) >> 9) / arg1;
    dz = ((arg0->unk64 * 25) >> 9) / arg1;

    D_800AE9D0 = D_800AE9D0 * 5 + 1;
    sp10.vx = arg0->unk24 - dx + ((s32) ((D_800AE9D0 >> 8) - 0x80) / 2);
    D_800AE9D0 = D_800AE9D0 * 5 + 1;
    sp10.vy = arg0->unk28 - (D_800AE9D0 >> 8);
    D_800AE9D0 = D_800AE9D0 * 5 + 1;
    sp10.vz = arg0->unk2C - dz + ((s32) ((D_800AE9D0 >> 8) - 0x80) / 2);
    Effect_Spawn_80069918(5, &sp10);
}
