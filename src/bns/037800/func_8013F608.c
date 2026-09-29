#include "ctx.h"

typedef struct Pair {
    s16 x0;
    s16 pad0;
    s16 y0;
    s16 pad1;
    s16 x1;
    s16 pad2;
    s16 y1;
    s16 pad3;
} Pair;

typedef struct Actor {
    u8 pad00[0x44];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x5C - 0x4C];
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x7F - 0x66];
    s8 unk7F;
    u8 pad80[0x88 - 0x80];
    u16 *unk88;
    u16 unk8C;
    u8 unk8E;
    s8 unk8F;
    Pair *unk90;
    u8 pad94[0xA0 - 0x94];
    s16 unkA0;
    u8 padA2[0xAC - 0xA2];
    s16 unkAC;
    u8 padAE[0xC8 - 0xAE];
    s8 unkC8;
    s8 unkC9;
    u8 padCA[0xDC - 0xCA];
    s8 unkDC;
    u8 padDD[0xE0 - 0xDD];
    s32 unkE0;
} Actor;

typedef struct Counter {
    u8 unk0;
    u8 unk1;
} Counter;

extern Counter D_800E7860;

extern s32 Math_AngleXZ_80046360(s32 x, s32 y);
extern s16 func_8002FC40(s16 a);
extern s16 func_8002FB70(s16 a);
extern void func_80051E54(Actor *a);

void func_8013F608(Actor *arg0) {
    Pair *p;
    s32 ang;

    arg0->unkA0 = 0x64;
    arg0->unk48 = 1;
    arg0->unk4A = -0x3DFD;
    arg0->unk44 = 0xE6;
    arg0->unk46 = 0x258;
    arg0->unkDC = 7;
    arg0->unkC8 = 0;
    arg0->unkC9 = 0;
    arg0->unkE0 = arg0->unkE0 & ~0x1000;
    arg0->unk8F = D_800E7860.unk1;
    D_800E7860.unk1 = D_800E7860.unk1 + 1;
    arg0->unk7F = 0;
    arg0->unk5C = *arg0->unk88;
    if (arg0->unk8C != 0) {
        p = arg0->unk90;
        ang = Math_AngleXZ_80046360(p->x1 - p->x0, p->y1 - p->y0);
        arg0->unkAC = (ang + 0x1400) % 0x1000;
        arg0->unk60 = func_8002FC40(arg0->unkAC);
        arg0->unk64 = func_8002FB70(arg0->unkAC);
        arg0->unk62 = 0;
    }
    func_80051E54(arg0);
}
