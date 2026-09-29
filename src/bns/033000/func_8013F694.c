#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Obj {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    char pad2C[0x44 - 0x2C];
    s16 unk44;
    char pad46[0x48 - 0x46];
    s16 unk48;
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    u16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char pad66[0x74 - 0x66];
    s32 unk74;
    char pad78[0x7F - 0x78];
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
    char pad9A[0x9C - 0x9A];
    s16 unk9C;
    char pad9E[0xA0 - 0x9E];
    s16 unkA0;
    char padA2[0xAA - 0xA2];
    s16 unkAA;
    s16 unkAC;
    char padAE[0xB0 - 0xAE];
    s16 unkB0;
    char padB2[0xC8 - 0xB2];
    u8 unkC8;
    u8 unkC9;
    char padCA[0xCF - 0xCA];
    u8 unkCF;
    char padD0[0xE0 - 0xD0];
    u32 unkE0;
} Obj;

extern u16 D_800AE9D0;

extern s32 func_80057160(Obj *, s32, s32);
extern void func_8013F144(Obj *);
extern s32 Obj_Countdown_800558AC(Obj *, s32);
extern void func_8013F26C(Obj *);
extern void func_8013F484(Obj *);
extern void func_8013F100(Obj *);
extern s32 func_8013F3A4(Obj *);
extern s32 func_80055738(Obj *, s32, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Obj *);
extern void func_8013F5FC(Obj *);

void func_8013F694(Obj *obj) {
    u16 t;

    if (!((obj->unkE0 >> 3) & 1)) {
        obj->unkA0 = 0x64;
        obj->unkB0 = 0x16;
        t = D_800AE9D0 * 5 + 1;
        D_800AE9D0 = t;
        obj->unkAA = (((t >> 8) * 3 << 12) / 360) % 0x1000;
        obj->unk4A = -0x3F00;
        obj->unk48 = 0;
        obj->unkE0 &= ~0x1000;
        obj->unkC8 = 0x1E;
        obj->unkE0 |= 0x2000;
        obj->unk74 = func_80057160(obj, 0x11, 0xA1);
        obj->unk7F = 0;
        obj->unk5C = obj->unk88[0].unk0;
        obj->unkE0 |= 8;
    }
    switch (obj->unk80) {
    case 1:
        func_8013F144(obj);
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            func_8013F26C(obj);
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
        func_8013F484(obj);
        break;
    case 4:
        func_8013F100(obj);
        if (func_8013F3A4(obj) != 0) {
            obj->unkAA = 0;
            obj->unkE0 |= 1;
        }
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            obj->unk80 = 5;
            obj->unk7F = 4;
            obj->unk5C = obj->unk88[4].unk0;
        }
        break;
    case 5:
        obj->unk28 -= 0x32;
        if (obj->unk28 - 0x1F4 < obj->unk9C - 0x334) {
            if (obj->unkE0 & 1) {
                obj->unk80 = 7;
                obj->unk7F = 1;
                obj->unk5C = obj->unk88[1].unk0;
            } else {
                obj->unk80 = 6;
                obj->unk7F = 3;
                obj->unk5C = obj->unk88[3].unk0;
            }
        }
        func_8013F100(obj);
        break;
    case 6:
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            obj->unk80 = 1;
            obj->unk7F = 0;
            obj->unk5C = obj->unk88[0].unk0;
        }
        break;
    case 7:
        func_8013F100(obj);
        if (func_80055738(obj, -0xEC2, obj->unk9C, 0x731, 0x2C) != 0) {
            obj->unk80 = 8;
            obj->unk7F = 1;
            obj->unk5C = obj->unk88[1].unk0;
            obj->unkE0 &= ~1;
            obj->unk96 = 0x3E;
        } else {
            Obj_ApplyVelocity_80055510(obj);
        }
        break;
    case 8:
        obj->unk28 += obj->unk96;
        obj->unk96 -= 5;
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            obj->unk80 = 1;
            obj->unk7F = 0;
            obj->unk5C = obj->unk88[0].unk0;
        }
        break;
    }
    func_8013F5FC(obj);
}
