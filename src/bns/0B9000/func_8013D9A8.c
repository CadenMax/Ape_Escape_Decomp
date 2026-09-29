#include "ctx.h"

typedef struct Unk8013E730 {
    u8 unk00[0x1C];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 unk2E[0x73 - 0x2E];
    u8 unk73;
    u8 unk74[0x10];
    u8 unk84[0xAC - 0x84];
    s16 unkAC;
    s16 unkAE;
} Unk8013E730;

extern u16 D_800AE9D0;
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Effect_Spawn_80069918(s32, s16 *);
extern void Obj_PlaySE_80055424(Unk8013E730 *, s32);

void func_8013D9A8(Unk8013E730 *arg0) {
    s16 sp10[3];
    s32 angle;
    s32 delta;
    s32 base;

    D_800AE9D0 = (D_800AE9D0 * 5) + 1;
    delta = (((s32) (D_800AE9D0 >> 8)) << 12) / 510;
    base = arg0->unkAC + delta;
    angle = (base + 0xC00) % 0x1000;
    sp10[0] = arg0->unk24 + ((func_8002FC40(angle) << 8) >> 12);
    D_800AE9D0 = (D_800AE9D0 * 5) + 1;
    sp10[1] = arg0->unk28 - ((D_800AE9D0 >> 9) + 0xFA);
    sp10[2] = arg0->unk2C + ((func_8002FB70(angle) << 8) >> 12);
    Effect_Spawn_80069918(0x102, sp10);
    Obj_PlaySE_80055424(arg0, 0x6C);
    Obj_PlaySE_80055424(arg0, 0x4D);
}
