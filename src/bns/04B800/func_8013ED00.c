#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Obj {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x44 - 0x30];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Entry *unk88;
    char pad8C[3];
    u8 unk8F;
    char pad90[0x94 - 0x90];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    char pad9A[0x9C - 0x9A];
    s16 unk9C;
    char pad9E[0xA0 - 0x9E];
    s16 unkA0;
    char padA2[0xC8 - 0xA2];
    u8 unkC8;
    char padC9[0xE0 - 0xC9];
    u32 unkE0;
} Obj;

typedef struct {
    u8 unk0;
    u8 unk1;
} Counter;

extern Counter D_800E7860;
extern u8 D_80140AC8[];

extern s32 Obj_Countdown_800558AC(Obj *, s32);
extern s32 func_80056C78(Obj *, s32, s32, s32);
extern s32 func_80057014(Obj *, s32);
extern s32 func_80058240(Obj *, s32, s16, s16, s16, s32, s32);
extern void func_800A3820(void *, s32, s32);
extern void func_80070310(SVECTOR *, void *);
extern void func_80051EB8(Obj *, s32);

void func_8013ED00(Obj *obj) {
    SVECTOR b;
    SVECTOR a;
    s16 y;

    if (!((obj->unkE0 >> 3) & 1)) {
        obj->unk96 = 0x96;
        obj->unk44 = 1;
        obj->unk4A = -0x7DFD;
        obj->unk48 = 1;
        obj->unkA0 = 0;
        obj->unk98 = 0;
        obj->unk94 = 0;
        obj->unk8F = 0;
        obj->unkE0 &= ~0x1000;
        obj->unk9C = obj->unk28;
        Obj_Countdown_800558AC(obj, 0x32);
        obj->unk7F = 0;
        obj->unk5C = obj->unk88[0].unk0;
        obj->unkE0 |= 8;
    }
    switch (obj->unk80) {
    case 1:
        obj->unkC8 = 0;
        obj->unkA0 += 6;
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            obj->unkC8 = 10;
            obj->unk80 = 2;
        }
        break;
    case 2:
        obj->unk96 += 6;
        obj->unk28 += obj->unk96;
        y = func_80056C78(obj, 0, 0, 0);
        if (y < obj->unk28) {
            obj->unk28 = y;
            obj->unk80 = 3;
            obj->unk8F++;
        }
        if (func_80057014(obj, 0x1F4) != 0) {
            func_80058240(obj, 0x190, obj->unk24, obj->unk28 + 0x64, obj->unk2C, 0xA01, 0x203);
        } else if (obj->unk28 < y - 0x2BC) {
            func_80058240(obj, 0x190, obj->unk24, obj->unk28, obj->unk2C, 1, 0x101);
        }
        break;
    case 3:
        func_800A3820(&a, 0, 8);
        a.vx = obj->unk24;
        a.vy = obj->unk28;
        a.vz = obj->unk2C;
        b = a;
        func_80070310(&b, D_80140AC8);
        func_80051EB8(obj, 0);
        D_800E7860.unk1--;
        break;
    }
}
