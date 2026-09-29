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
    char pad46[0x4A - 0x46];
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    u16 unk5C;
    char pad5E[0x7D - 0x5E];
    u8 unk7D;
    char pad7E;
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 unk82;
    u8 unk83;
    char pad84[0x88 - 0x84];
    Entry *unk88;
    u16 unk8C;
    u8 unk8E;
    char pad8F[0x9A - 0x8F];
    s16 unk9A;
    char pad9C[2];
    s16 unk9E;
    s16 unkA0;
    char padA2[2];
    s16 unkA4;
    char padA6[0xAE - 0xA6];
    s16 unkAE;
    s16 unkB0;
    char padB2[2];
    s32 unkB4;
    char padB8[0xC8 - 0xB8];
    u8 unkC8;
    char padC9[0xCD - 0xC9];
    u8 unkCD;
    char padCE[0xDC - 0xCE];
    u8 unkDC;
    char padDD[0xE0 - 0xDD];
    u32 unkE0;
} Obj;

extern void func_80058658(Obj *, s32);
extern void func_8005868C(Obj *, s32);
extern void func_80058154(Obj *, s32);
extern void func_8013D868(Obj *);
extern void func_8013D834(Obj *);
extern s32 func_8005656C(Obj *, s32, s32, s32, s32);
extern s32 func_800585F0(Obj *, s32, s32, s32);
extern void func_8013D6CC(Obj *);
extern void func_8013D738(Obj *);
extern s32 func_8005830C(Obj *, s32);
extern void Obj_PlaySE_80055424(Obj *, s32);
extern s32 func_80058240(Obj *, s32, s16, s16, s16, s32, s32);
extern void func_8013D6EC(Obj *);
extern void func_8013D764(Obj *);
extern s32 Obj_Countdown_800558AC(Obj *, s32);

void func_8013D8CC(Obj *obj) {
    if (!((obj->unkE0 >> 3) & 1)) {
        obj->unkA0 = 0x50;
        obj->unkB0 = 0x5B;
        obj->unk4A = -0x4000;
        obj->unk44 = 0x50;
        obj->unkCD = 3;
        obj->unk83 = 2;
        obj->unkC8 = 0xF;
        obj->unk81 = 3;
        obj->unk7D = 0xA;
        obj->unkDC = 0;
        obj->unk7F = 0;
        obj->unkE0 &= ~0x1000;
        obj->unkE0 |= 0x200000;
        obj->unk5C = obj->unk88[0].unk0;
        if (obj->unk8C != 0) {
            func_80058658(obj, 0);
            func_8005868C(obj, 1);
        }
        obj->unkE0 |= 8;
    }
    func_80058154(obj, obj->unk44);
    if (obj->unk82 != 0) {
        return;
    }
    if ((obj->unkE0 >> 20) & 1) {
        obj->unkE0 &= ~0x100000;
        if (obj->unk81 == 0) {
            func_8013D868(obj);
            return;
        }
    }
    func_8013D834(obj);
    switch (obj->unk80) {
    case 1:
        if (func_8005656C(obj, obj->unk9A, obj->unk28, obj->unk9E, obj->unkA4) == 0) {
            obj->unk80 = 2;
            obj->unk7F = 1;
            obj->unk5C = obj->unk88[obj->unk7F].unk0;
            obj->unk8E = 1;
            obj->unkE0 |= 0x1000;
        }
        break;
    case 2:
        if (func_800585F0(obj, 0x32, 0, 1) != 0) {
            func_8013D6CC(obj);
        } else {
            func_8013D738(obj);
        }
        if (func_8005830C(obj, 0) == 6) {
            obj->unk80 = 3;
            obj->unk7F = 2;
            obj->unk5C = obj->unk88[2].unk0;
            Obj_PlaySE_80055424(obj, 0xB1);
        } else {
            obj->unkB4 = func_80058240(obj, 0x82, obj->unk24, obj->unk28 - 0x64, obj->unk2C, 1, 0x202);
        }
        break;
    case 3:
        func_8013D6EC(obj);
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            func_8013D6CC(obj);
        }
        break;
    case 4:
        func_8013D764(obj);
        break;
    case 5:
        if (obj->unkAE == 0 && obj->unk7F != 0) {
            obj->unk7F = 0;
            obj->unk5C = obj->unk88[0].unk0;
            Obj_Countdown_800558AC(obj, 0x3C);
            obj->unkE0 &= ~0x1000;
        }
        if (Obj_Countdown_800558AC(obj, -1) == 0 && obj->unk7F == 0) {
            obj->unk80 = 1;
        }
        break;
    }
}
