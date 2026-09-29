#include "ctx.h"

typedef struct Entry {
    u8 pad0[6];
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 padC[0x2C];
} Entry;

typedef struct Big {
    u8 pad0[0x8214];
    Entry *unk8214;
} Big;

typedef struct Obj {
    u8 pad0[0x44];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x10];
    s16 unk5C;
    u8 pad5E[0x12];
    u16 unk70;
    u8 pad72[0xD];
    s8 unk7F;
    u8 pad80[8];
    u16 *unk88;
    u16 unk8C;
    s8 unk8E;
    u8 pad8F[0x51];
    u32 unkE0;
} Obj;

extern Big D_800EC410;

extern void func_80058658(Obj *, s32);
extern void func_8005868C(Obj *, s32);
extern void func_8013D3B8(Obj *);
extern s16 func_8013D000(Obj *);
extern s32 func_8013D0B0(Obj *, s32, s32);
extern void func_800585F0(Obj *, s16, s16, s16);
extern void Obj_ApplyVelocity_80055510(Obj *);
extern void func_8013D294(Obj *);
extern void func_8013D430(Obj *);

void func_8013D518(Obj *arg0) {
    if (!((arg0->unkE0 >> 3) & 1)) {
        arg0->unk4A = -0x4000;
        arg0->unk8E = 0;
        arg0->unk44 = 0;
        arg0->unk48 = 0;
        arg0->unkE0 &= ~0x1000;
        arg0->unkE0 &= ~1;
        if (arg0->unk8C != 0) {
            func_80058658(arg0, 0);
            func_8005868C(arg0, 1);
        }
        arg0->unkE0 |= 0x40;
        D_800EC410.unk8214[arg0->unk70].unk6 = 0xFA;
        D_800EC410.unk8214[arg0->unk70].unkA = 0xFA;
        arg0->unk7F = 0;
        arg0->unk5C = *arg0->unk88;
        arg0->unkE0 |= 8;
    }
    func_8013D3B8(arg0);
    func_8013D000(arg0);
    func_800585F0(arg0, func_8013D0B0(arg0, 0x14, 8), 0, 0);
    Obj_ApplyVelocity_80055510(arg0);
    func_8013D294(arg0);
    func_8013D430(arg0);
}
