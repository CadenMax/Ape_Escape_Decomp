#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Obj {
    char pad0[0x44];
    s16 unk44;
    char pad46[0x5C - 0x46];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Entry *unk88;
    char pad8C[0xB0 - 0x8C];
    s16 unkB0;
    char padB2[0xE0 - 0xB2];
    u32 unkE0;
} Obj;

extern void func_80140214(Obj *);
extern void func_80058154(Obj *, s32);
extern void func_8013F844(Obj *);
extern void func_8013FDF0(Obj *);
extern void func_801400B0(Obj *);
extern void func_8013FF1C(Obj *);
extern s32 Obj_Countdown_800558AC(Obj *, s32);
extern void func_8013FA90(Obj *, SVECTOR *);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void func_8013FE94(Obj *);
extern void func_8013FE4C(Obj *);
extern void func_8013FD9C(Obj *, s32);
extern void func_80140150(Obj *);

void func_801402E8(Obj *obj) {
    SVECTOR v;

    if (!((obj->unkE0 >> 3) & 1)) {
        func_80140214(obj);
        obj->unkE0 |= 8;
    }
    func_80058154(obj, obj->unk44);
    func_8013F844(obj);
    switch (obj->unk80) {
    case 1:
        func_8013FDF0(obj);
        break;
    case 2:
        func_801400B0(obj);
        break;
    case 3:
        func_8013FF1C(obj);
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            func_8013FA90(obj, &v);
            if (Player_WithinXZ_80057114(v.vx, v.vz, 0x400) != 0) {
                obj->unk80 = 4;
                obj->unk7F = 2;
                obj->unk5C = obj->unk88[2].unk0;
                obj->unkB0 = 5;
                obj->unkE0 &= ~1;
            }
        }
        break;
    case 4:
        func_8013FF1C(obj);
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            obj->unk80 = 5;
            obj->unk7F = 1;
            obj->unk5C = obj->unk88[1].unk0;
        }
        break;
    case 5:
        func_8013FE94(obj);
        func_8013FF1C(obj);
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            if (obj->unkE0 & 1) {
                func_8013FE4C(obj);
            }
        }
        break;
    case 6:
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            obj->unk80 = 3;
            obj->unk7F = 0;
            obj->unk5C = obj->unk88[0].unk0;
            Obj_Countdown_800558AC(obj, 0x3C);
        }
        break;
    case 7:
        func_8013FD9C(obj, 0);
        func_80140150(obj);
        func_8013FDF0(obj);
        break;
    }
}
