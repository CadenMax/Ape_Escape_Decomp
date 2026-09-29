#include "ctx.h"

typedef struct Unk8013D3B4 {
    u8 unk00[0x60];
    s16 unk60;
    u8 unk62[0x2];
    s16 unk64;
    u8 unk66[0x2E];
    s16 unk94;
    u8 unk96[0x2];
    s16 unk98;
    u8 unk9A[0x10];
    s16 unkAA;
    s16 unkAC;
    u8 unkAE[0x34];
    u16 unkE2;
} Unk8013D3B4;

extern s32 func_8013D2FC(Unk8013D3B4 *, s32, s32);
extern s32 func_80055390(Unk8013D3B4 *, s32);
extern void Obj_ApplyVelocity_80055510(Unk8013D3B4 *);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

s32 func_8013D3B4(Unk8013D3B4 *arg0) {
    s32 var_s1;
    s32 temp_v1;
    s32 temp_v0;
    s32 temp_a1_2;

    if ((arg0->unkE2 & 1) == 0) {
        var_s1 = (func_8013D2FC(arg0, -1, 0) != 0) * 2;
    } else {
        var_s1 = 1;
        arg0->unk94 = 0;
        arg0->unk98 = 0;
    }
    if (func_80055390(arg0, 0) != 0) {
        var_s1 = 1;
    }
    if (var_s1 == 0) {
        Obj_ApplyVelocity_80055510(arg0);
    }
    temp_v1 = (arg0->unkAC + 0x16) % 0x1000;
    temp_v0 = arg0->unkAA - 0x1000;
    temp_a1_2 = temp_v1 - temp_v0;
    if ((u32) (((temp_a1_2 + 0x800) % 0x1000) - 0x2AA) >= 0xAACU) {
        arg0->unkAC = temp_v1;
        arg0->unk60 = func_8002FC40((s16) temp_v1);
        arg0->unk64 = func_8002FB70(arg0->unkAC);
    }
    return var_s1;
}
