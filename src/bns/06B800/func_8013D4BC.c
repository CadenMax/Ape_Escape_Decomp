#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct EntryA {
    s8 pad0[6];
    s16 unk6;
    s8 pad8[2];
    s16 unkA;
    s8 padC[0x38 - 0xC];
} EntryA;

typedef struct Glob {
    s8 pad0[0x8214];
    EntryA *unk8214;
} Glob;

typedef struct Obj {
    char pad0[0x28];
    s32 unk28;
    char pad2C[0x44 - 0x2C];
    s16 unk44;
    char pad46[2];
    s16 unk48;
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    u16 unk5C;
    char pad5E[0x70 - 0x5E];
    u16 unk70;
    char pad72[0x7F - 0x72];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Entry *unk88;
    u16 unk8C;
    u8 unk8E;
    char pad8F[0x9C - 0x8F];
    s16 unk9C;
    char pad9E[0xB0 - 0x9E];
    s16 unkB0;
    char padB2[0xE0 - 0xB2];
    u32 unkE0;
} Obj;

extern Glob D_800EC410;
extern u8 D_800E78A2;

extern void func_80058658(Obj *, s32);
extern void func_8005868C(Obj *, s32);
extern s32 Obj_Countdown_800558AC(Obj *, s32);
extern s16 func_8013D2B8(Obj *, s32, s32);
extern s32 func_800585F0(Obj *, s32, s32, s32);
extern void func_8013D454(Obj *);
extern s32 func_8013D3FC(Obj *);
extern void func_8013D4A8(Obj *);
extern void Obj_ApplyVelocity_80055510(Obj *);
extern void func_8013D3D0(Obj *);

void func_8013D4BC(Obj *obj) {
    if (!((obj->unkE0 >> 3) & 1)) {
        obj->unkB0 = 0x16;
        obj->unk4A = -0x4000;
        obj->unkE0 &= ~0x1000;
        obj->unk8E = 0;
        obj->unk44 = 0;
        obj->unk48 = 0;
        if (obj->unk8C != 0) {
            func_80058658(obj, 0);
            func_8005868C(obj, 1);
            obj->unk9C = obj->unk28 -= 0x64;
        }
        obj->unk80 = 1;
        obj->unkE0 &= ~0x40;
        D_800EC410.unk8214[obj->unk70].unk6 = 0xFA;
        D_800EC410.unk8214[obj->unk70].unkA = 0xFA;
        obj->unk7F = 0;
        obj->unk5C = obj->unk88[0].unk0;
        obj->unkE0 |= 8;
    }
    switch (obj->unk80) {
    case 1:
        if (D_800E78A2 == 1) {
            obj->unk80 = 2;
            Obj_Countdown_800558AC(obj, 0x28);
        }
        break;
    case 2:
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            if (func_800585F0(obj, func_8013D2B8(obj, 0x34, 8), 0, 0) != 0 && obj->unk8E == 3) {
                obj->unk80 = 3;
                func_8013D454(obj);
            }
            Obj_ApplyVelocity_80055510(obj);
        }
        break;
    case 3:
        if (func_8013D3FC(obj) != 0) {
            obj->unk80 = 4;
            Obj_Countdown_800558AC(obj, 0x1E);
        }
        break;
    case 4:
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            obj->unk80 = 5;
        }
        break;
    case 5:
        func_800585F0(obj, func_8013D2B8(obj, 0x34, 8), 0, 0);
        if (obj->unk8E == 0) {
            func_8013D4A8(obj);
        }
        Obj_ApplyVelocity_80055510(obj);
        break;
    }
    func_8013D3D0(obj);
}
