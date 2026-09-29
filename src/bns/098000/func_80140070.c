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
    char pad46[0x5C - 0x46];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Entry *unk88;
    char pad8C[0xA0 - 0x8C];
    s16 unkA0;
    char padA2[0xB0 - 0xA2];
    s16 unkB0;
    char padB2[0xC8 - 0xB2];
    u8 unkC8;
    char padC9[0xE0 - 0xC9];
    u32 unkE0;
} Obj;

extern s32 D_800EC2C8;
extern s32 D_80140D50;
extern s32 D_80140D48;

extern s32 func_8013D280(void);
extern void func_80051EB8(Obj *, s32);
extern void func_80058154(Obj *, s32);
extern void func_8014001C(Obj *);
extern void func_8005698C(Obj *);
extern s32 Obj_Countdown_800558AC(Obj *, s32);
extern s32 func_8013FE5C(Obj *, s32);
extern void func_8013FEF0(Obj *);
extern void func_80055E8C(Obj *, s32);
extern void func_80055480(Obj *);
extern void func_8013FEB0(Obj *);
extern void func_8013FF58(Obj *);
void func_80140070(Obj *obj) {
    s32 d;

    if (!((obj->unkE0 >> 3) & 1)) {
        obj->unkA0 = 100;
        obj->unkB0 = 0xB6;
        obj->unk80 = 1;
        obj->unk7F = 0;
        obj->unkE0 &= ~0x1000;
        D_80140D50 = 0;
        obj->unk5C = obj->unk88[0].unk0;
        obj->unkE0 |= 8;
    }
    d = D_800EC2C8 - obj->unk28;
    if ((d >= 0 ? d : obj->unk28 - D_800EC2C8) < 0x600) {
        obj->unkC8 = 10;
    } else {
        obj->unkC8 = 0;
    }
    if (func_8013D280() != 0) {
        func_80051EB8(obj, 0);
        return;
    }
    func_80058154(obj, obj->unk44);
    func_8014001C(obj);
    switch (obj->unk80) {
    case 1:
        func_8005698C(obj);
        if (D_80140D48 != 0) {
            func_8013FF58(obj);
        }
        break;
    case 2:
        func_8005698C(obj);
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            if (func_8013FE5C(obj, 0) != 0) {
                obj->unk80 = 3;
                obj->unk7F = 2;
                obj->unk5C = obj->unk88[2].unk0;
            }
        }
        break;
    case 3:
        if (func_8013FE5C(obj, 0x12C) != 0) {
            func_8013FEF0(obj);
            func_80055E8C(obj, 0x28);
            func_80055480(obj);
            func_8013FEB0(obj);
        } else {
            func_8013FF58(obj);
        }
        break;
    }
}
