#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Obj {
    char pad0[0x28];
    s32 unk28;
    char pad2C[0x44 - 0x2C];
    s16 unk44;
    s16 unk46;
    char pad48[0x5C - 0x48];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 unk82;
    char pad83[0x88 - 0x83];
    Entry *unk88;
    char pad8C[0x8F - 0x8C];
    u8 unk8F;
    char pad90[0x9C - 0x90];
    s16 unk9C;
    char pad9E[0xA0 - 0x9E];
    s16 unkA0;
    char padA2[0xB0 - 0xA2];
    s16 unkB0;
    char padB2[0xC8 - 0xB2];
    u8 unkC8;
    char padC9[0xCA - 0xC9];
    s8 unkCA;
    char padCB[0xDC - 0xCB];
    u8 unkDC;
    char padDD[0xE0 - 0xDD];
    u32 unkE0;
} Obj;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} State;

extern Obj D_800E6A20_zako[];
extern State D_801413F0;

extern void func_8013E22C(Obj *, Obj *);
extern void func_8013DE6C(Obj *);
extern void func_80058154(Obj *, s32);
extern void func_8013E020(Obj *);
extern void func_8013DF40(Obj *);
extern void func_8013E1A0(Obj *);
extern void func_800570F4(Obj *, s32);

void func_8013E2BC(Obj *obj) {
    Obj *o = &D_800E6A20_zako[obj->unkCA];
    u32 f;

    if (!((obj->unkE0 >> 3) & 1)) {
        obj->unkB0 = 0x16;
        obj->unkC8 = 0x10;
        obj->unk81 = 0x12;
        obj->unk44 = 0x8C;
        obj->unk46 = 0x118;
        obj->unkA0 = 0;
        obj->unkDC = 0;
        obj->unkE0 &= ~0x1000;
        obj->unkE0 |= 0x200000;
        obj->unk81 = 0xC;
        f = obj->unkE0;
        f &= ~0x80000;
        f |= (obj->unk8F & 1) << 19;
        obj->unkE0 = f;
        func_8013E22C(obj, o);
        obj->unk80 = 1;
        obj->unk7F = 0;
        obj->unk5C = obj->unk88[0].unk0;
        obj->unkE0 |= 8;
    }
    if (obj->unk82 != 0) {
        return;
    }
    if ((obj->unkE0 >> 20) & 1) {
        func_8013DE6C(obj);
        return;
    }
    func_80058154(obj, obj->unk44);
    func_8013E020(obj);
    switch (obj->unk80) {
    case 1:
        if (o->unk80 == 2) {
            obj->unk80 = o->unk80;
            obj->unk7F = 1;
            obj->unk5C = obj->unk88[1].unk0;
        }
        break;
    case 2:
        if (o->unk80 == 3) {
            obj->unk80 = o->unk80;
            obj->unk7F = 2;
            obj->unk5C = obj->unk88[2].unk0;
        }
        break;
    case 3:
        func_8013E22C(obj, o);
        func_8013DF40(obj);
        if (D_801413F0.unk0 != 0) {
            func_8013E1A0(obj);
        }
        break;
    case 4:
        func_800570F4(obj, obj->unk88[obj->unk7F].unk2);
        func_8013E22C(obj, o);
        func_8013DF40(obj);
        if (D_801413F0.unk0 != 1) {
            func_8013E1A0(obj);
        }
        break;
    case 5:
        func_8013DF40(obj);
        if (D_801413F0.unk10 < obj->unk8F) {
            obj->unk28 = obj->unk9C + D_801413F0.unkC;
        }
        if (D_801413F0.unk0 == 0) {
            obj->unk80 = 3;
            obj->unk7F = 2;
            obj->unk5C = obj->unk88[2].unk0;
        }
        break;
    }
}
