#include "ctx.h"

typedef struct {
    u8 pad0[0x44];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x10];
    s16 unk5C;
    u8 pad5E[0x2];
    s16 unk60;
    u8 pad62[0x2];
    s16 unk64;
    u8 pad66[0xE];
    s32 unk74;
    u8 pad78[0x4];
    s8 unk7C;
    u8 pad7D[0x2];
    u8 unk7F;
    u8 pad80;
    u8 unk81;
    u8 pad82[0x6];
    u16 *unk88;
    u16 unk8C;
    u8 pad8E[0x6];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    u8 pad9A[0x6];
    s16 unkA0;
    u8 padA2[0xA];
    s16 unkAC;
    u8 padAE[0x2];
    s16 unkB0;
    u8 padB2[0x16];
    u8 unkC8;
    u8 padC9[0x14];
    u8 unkDD;
    u8 padDE[0x2];
    u32 unkE0;
} Obj;

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern s32 func_80057160(Obj *, s32, s32);
extern void func_80058658(Obj *, s32);
extern void func_8005868C(Obj *, s32);

void func_8013DD5C(Obj *obj) {
    obj->unkB0 = 0x16;
    obj->unk48 = 1;
    obj->unk4A = -0x3DFD;
    obj->unkC8 = 7;
    obj->unk44 = 0x118;
    obj->unk81 = 3;
    obj->unkA0 = 400;
    obj->unkDD = 0xFF;
    obj->unk46 = 400;
    obj->unk98 = 0;
    obj->unk96 = 0;
    obj->unk94 = 0;
    obj->unkAC = 0;
    obj->unkE0 &= ~0x1000;
    obj->unk60 = func_8002FC40(0);
    obj->unk64 = func_8002FB70(obj->unkAC);
    if (obj->unk8C != 0) {
        func_80058658(obj, 0);
        func_8005868C(obj, 1);
    }
    obj->unkE0 |= 0x2000;
    obj->unk74 = func_80057160(obj, 9, 0);
    obj->unk7C = -1;
    obj->unk7F = 4;
    obj->unk5C = obj->unk88[8];
}
