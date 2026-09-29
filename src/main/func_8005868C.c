#include "ctx.h"

typedef struct Vec8 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} Vec8;

typedef struct Struct8005868C {
    char pad0[0x24];
    u16 unk24;
    char pad26[0x2C - 0x26];
    u16 unk2C;
    char pad2E[0x60 - 0x2E];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char pad66[0x90 - 0x66];
    Vec8 *unk90;
    char pad94[0xAC - 0x94];
    s16 unkAC;
} Struct8005868C;

extern void func_80030200(s16 *a, s16 *b);
extern s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1);

void func_8005868C(Struct8005868C *arg0, s16 arg1) {
    Vec8 *pt;
    s16 *vec;
    s32 temp;

    pt = &arg0->unk90[arg1];
    vec = &arg0->unk60;
    arg0->unk60 = pt->unk0 - arg0->unk24;
    arg0->unk62 = 0;
    arg0->unk64 = pt->unk4 - arg0->unk2C;
    func_80030200(vec, vec);
    temp = Math_AngleXZ_80046360(arg0->unk60, arg0->unk64) + 0x1000;
    arg0->unkAC = temp % 0x1000;
}
