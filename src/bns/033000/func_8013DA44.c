#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Obj {
    char pad0[0x24];
    s32 unk24;
    char pad28[0x44 - 0x28];
    s16 unk44;
    char pad46[0x5C - 0x46];
    u16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char pad66[0x7F - 0x66];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    char pad82[0x88 - 0x82];
    Entry *unk88;
    char pad8C[2];
    u8 unk8E;
    char pad8F[0x94 - 0x8F];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    char pad9A[0xAC - 0x9A];
    s16 unkAC;
    char padAE[0xB0 - 0xAE];
    s16 unkB0;
    char padB2[0xC9 - 0xB2];
    u8 unkC9;
    char padCA[0xCF - 0xCA];
    u8 unkCF;
    char padD0[0xE0 - 0xD0];
    u32 unkE0;
} Obj;

extern s32 D_80141154;

extern void func_8013D95C(Obj *);
extern void func_80058154(Obj *, s32);
extern void func_8013D5A4(Obj *);
extern void func_8013D1B0(Obj *);
extern void func_800585F0(Obj *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Obj *);
extern s32 Obj_Countdown_800558AC(Obj *, s32);
extern void func_8013D8AC(Obj *);
extern void func_8013D7D4(Obj *);
extern s16 func_8013D6C4(Obj *, s32, s32, s32);
extern s32 func_8013D648(Obj *, s32, s32);
extern void func_8013D80C(Obj *);
extern void func_8013D260(Obj *);
extern void func_80057524(Obj *, s32, s32, s32, s32);
extern s16 func_8005848C(Obj *, s32 *, s32, s32);
extern void func_8013D468(Obj *);

void func_8013DA44(Obj *obj) {
    s32 t;
    s32 t2;

    if (!((obj->unkE0 >> 3) & 1)) {
        func_8013D95C(obj);
        obj->unkE0 |= 8;
    }
    func_80058154(obj, obj->unk44);
    if (obj->unkCF == 4) {
        obj->unk81 = 0;
        obj->unkCF = 0;
    }
    obj->unkB0 = 0x2D;
    func_8013D5A4(obj);
    func_8013D1B0(obj);
    switch (obj->unk80) {
    case 1:
        func_800585F0(obj, 0x14, 0, 1);
        Obj_ApplyVelocity_80055510(obj);
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            func_8013D8AC(obj);
        }
        break;
    case 6:
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            t = -obj->unk60;
            t2 = -obj->unk64;
            obj->unk60 = t;
            obj->unk64 = t2;
            obj->unkAC = (obj->unkAC + 0x800) % 0x1000;
            func_8013D7D4(obj);
        }
        break;
    case 2:
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            obj->unk80 = 3;
            obj->unk7F = 1;
            obj->unk5C = obj->unk88[1].unk0;
        }
        break;
    case 3:
        if (func_8013D6C4(obj, 0x3E, 0x12C, 0) != 0 || func_8013D648(obj, 0xA00, 0) == 0) {
            func_8013D80C(obj);
        } else {
            func_8013D260(obj);
        }
        break;
    case 4:
        func_8013D260(obj);
        Obj_ApplyVelocity_80055510(obj);
        func_80057524(obj, 6, 0, 0, 0);
        if (obj->unk7F == 8 && obj->unk5C == obj->unk88[obj->unk7F].unk2) {
            obj->unk7F = 3;
            obj->unk5C = obj->unk88[3].unk0;
        }
        if (obj->unkC9 == 0 || --obj->unkC9 == 0 || func_8005848C(obj, &obj->unk24, 0x32, obj->unk8E) != 0) {
            obj->unk80 = 5;
            obj->unk98 = 0;
            obj->unk96 = 0;
            obj->unk94 = 0;
            obj->unk7F = 9;
            obj->unk5C = obj->unk88[9].unk0;
        }
        break;
    case 5:
        if (obj->unk7F == 9) {
            func_8013D260(obj);
        }
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            obj->unk80 = 1;
            obj->unk7F = 0;
            obj->unk5C = obj->unk88[0].unk0;
            if (D_80141154 != 0) {
                D_80141154 = 0;
                Obj_Countdown_800558AC(obj, 0x5A);
            }
        }
        break;
    case 8:
        func_8013D468(obj);
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            obj->unk80 = 1;
            obj->unk7F = 0;
            obj->unk5C = obj->unk88[0].unk0;
        }
        break;
    }
    if (obj->unk81 == 0) {
        obj->unk5E = 1;
    }
}
