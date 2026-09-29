#include "ctx.h"

typedef struct Unk8013D9A8 {
    u8 unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 unk2E[0xAC - 0x2E];
    s16 unkAC;
} Unk8013D9A8;

extern u16 D_800AE9D0;
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Effect_Spawn_80069918(s32, s16 *);
extern void Obj_PlaySE_80055424(Unk8013D9A8 *, s32);

void func_8013D9A8(Unk8013D9A8 *arg0) {
    s16 pos[3];
    s32 ang;

    D_800AE9D0 = D_800AE9D0 * 5 + 1;
    ang = (arg0->unkAC + (s32) (((D_800AE9D0 & 0xFFFF) >> 8) << 12) / 510 + 0xC00) % 0x1000;
    pos[0] = arg0->unk24 + ((func_8002FC40(ang) << 8) >> 12);
    D_800AE9D0 = D_800AE9D0 * 5 + 1;
    pos[1] = arg0->unk28 - (((D_800AE9D0 & 0xFFFF) >> 9) + 0xFA);
    pos[2] = arg0->unk2C + ((func_8002FB70(ang) << 8) >> 12);
    Effect_Spawn_80069918(0x102, pos);
    Obj_PlaySE_80055424(arg0, 0x6C);
    Obj_PlaySE_80055424(arg0, 0x4D);
}
