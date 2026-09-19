#include "ctx.h"

typedef struct {
    u8 pad0[0x44];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x10];
    s16 unk5C;
    u8 pad5E[0x1F];
    u8 unk7D;
    u8 pad7E;
    u8 unk7F;
    u8 pad80[0x8];
    u16 *unk88;
    u8 pad8C[0x14];
    s16 unkA0;
    u8 padA2[0x8];
    s16 unkAA;
    u8 padAC[0x4];
    s16 unkB0;
    u8 padB2[0x16];
    u8 unkC8;
    u8 padC9[0x13];
    u8 unkDC;
    u8 padDD[0x3];
    u32 unkE0;
} Obj;

extern void func_80140504(void);
extern void func_80055F3C(Obj *, s32);

void func_80140760(Obj *obj) {
    s32 n = 0x32;

    obj->unkB0 = 0x7D;
    obj->unk48 = 1;
    obj->unk4A = 0x103;
    obj->unkC8 = 4;
    obj->unk44 = 0x1E;
    obj->unk7D = 0xA;
    obj->unkA0 = n;
    obj->unk46 = n;
    obj->unkAA = 0;
    obj->unkDC = 0;
    obj->unkE0 &= ~0x1000;
    func_80140504();
    func_80055F3C(obj, n);
    obj->unk7F = 0;
    obj->unk5C = *obj->unk88;
}
