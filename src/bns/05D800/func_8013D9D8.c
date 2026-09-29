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
    char pad5E[0x7C - 0x5E];
    s8 unk7C;
    char pad7D[2];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Entry *unk88;
    u8 unk8C;
    char pad8D;
    u8 unk8E;
    u8 unk8F;
    char pad90[0x94 - 0x90];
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
    s16 unkAE;
    s16 unkB0;
    char padB2[0xE0 - 0xB2];
    u32 unkE0;
} Obj;

typedef struct {
    u8 unk0;
    u8 unk1;
} Counter;

extern Counter D_800E7860;

extern void func_80058658(Obj *, s32);
extern void func_8005868C(Obj *, s32);
extern void func_80058154(Obj *, s32);
extern s8 func_8008850C(s32, s32, s32 *);
extern void func_800585F0(Obj *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Obj *);
extern s32 Obj_Countdown_800558AC(Obj *, s32);
extern void func_8013D98C(Obj *);
extern void func_800881F8(s32);
extern void func_80051EB8(Obj *, s32);

void func_8013D9D8(Obj *obj) {
    if (!((obj->unkE0 >> 3) & 1)) {
        obj->unkA0 = 0x190;
        obj->unk98 = 0;
        obj->unk96 = 0;
        obj->unk94 = 0;
        obj->unk8F = 0;
        obj->unk44 = 1;
        obj->unk46 = 0x320;
        obj->unk4A = -0x7EFD;
        obj->unk48 = 1;
        obj->unkAA = 0;
        obj->unkE0 &= ~0x1000;
        obj->unk8E = 1;
        obj->unkE0 &= ~0x40;
        func_80058658(obj, 0);
        func_8005868C(obj, 1);
        obj->unk96 = 0x64;
        obj->unk9C = obj->unk28;
        obj->unk28 += 0x3E8;
        obj->unk80 = 1;
        obj->unk7F = 0;
        obj->unk5C = obj->unk88[0].unk0;
        obj->unkE0 |= 8;
    }
    func_80058154(obj, obj->unk44);
    switch (obj->unk80) {
    case 1:
        obj->unk96 -= 7;
        obj->unk28 += obj->unk96;
        if (obj->unk9C >= obj->unk28) {
            obj->unk28 = obj->unk9C;
            obj->unk80 = 2;
            obj->unk7F = 1;
            obj->unk5C = obj->unk88[1].unk0;
        }
        func_8013D98C(obj);
        break;
    case 2:
        func_8013D98C(obj);
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            obj->unk7C = func_8008850C(0x707C, 0x1000, &obj->unk24);
            obj->unk80 = 3;
            obj->unk7F = 2;
            obj->unk5C = obj->unk88[2].unk0;
        }
        break;
    case 3:
        func_800585F0(obj, 0x28, 0, 1);
        if (obj->unk8E == 0) {
            obj->unk80 = 4;
            obj->unk96 = 0;
            obj->unkAE = 0;
            Obj_Countdown_800558AC(obj, 0x14);
        } else {
            Obj_ApplyVelocity_80055510(obj);
        }
        func_8013D98C(obj);
        break;
    case 4:
        obj->unk96 += 8;
        Obj_ApplyVelocity_80055510(obj);
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            func_800881F8(obj->unk7C);
            D_800E7860.unk1--;
            func_80051EB8(obj, 0);
        }
        break;
    }
}
