#include "ctx.h"
#include "player.h"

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
    u16 unk8C;
    u8 unk8E;
    char pad8F;
    char pad90[0xA0 - 0x90];
    s16 unkA0;
    char padA2[0xA4 - 0xA2];
    s16 unkA4;
    s16 unkA6;
    s16 unkA8;
    char padAA[0xAC - 0xAA];
    s16 unkAC;
    char padAE[0xB0 - 0xAE];
    s16 unkB0;
    char padB2[0xE0 - 0xB2];
    u32 unkE0;
} Obj;

extern Player D_800EC2A0_player;
extern void func_80058658(Obj *, s32);
extern void func_8005868C(Obj *, s32);
extern void func_8013D850(Obj *);
extern s32 func_8013DC34(Obj *, s32);
extern s32 func_8013D8BC(Obj *);
extern void Obj_TurnToward_8005687C(Obj *, s16, s16, s32, s32);
extern s32 func_8013DDA8(Obj *, s16);
extern void func_8013DE0C(Obj *, s32, s32);
extern void func_8013DEA8(Obj *);
extern void func_8013DF8C(Obj *);
extern void func_8013DF04(Obj *);
extern void func_8013E004(Obj *);

void func_8013E068(Obj *obj) {
    s16 t;
    s32 d;
    s32 k;

    if (!((obj->unkE0 >> 3) & 1)) {
        obj->unkB0 = 0x16;
        obj->unkA0 = 0x64;
        obj->unk44 = 0xC8;
        obj->unk48 = 1;
        obj->unk4A = -0x7EFF;
        obj->unk46 = 0;
        obj->unkAC = 0;
        obj->unkA8 = 0;
        obj->unkE0 &= ~0x1000;
        obj->unkE0 |= 0x200;
        obj->unkA4 = obj->unkA6;
        obj->unkA6 -= 0x190;
        obj->unkE0 &= ~0x80000;
        if (obj->unk8C != 0) {
            func_80058658(obj, 0);
            func_8005868C(obj, 1);
            obj->unk8E = 0;
            obj->unkB0 = 0x5B;
        }
        func_8013D850(obj);
        obj->unk7F = 0;
        obj->unk5C = obj->unk88[0].unk0;
        obj->unkE0 |= 8;
    }
    switch (obj->unk80) {
    case 1:
        if (obj->unkA8 != 0) {
            obj->unkA8 -= 20;
        }
        if (func_8013DC34(obj, (obj->unkA8 >> 3) + 0x21) == 0 && func_8013D8BC(obj) != 0) {
            obj->unk80 = 3;
            obj->unk7F = 2;
            obj->unk5C = obj->unk88[2].unk0;
        }
        break;
    case 3:
        d = obj->unk88[obj->unk7F].unk2;
        if (obj->unk5C < d - 0x19) {
            if (obj->unk8C == 0) {
                Obj_TurnToward_8005687C(obj, D_800EC2A0_player.posX - obj->unk24, D_800EC2A0_player.posZ - obj->unk2C, 0, 0x5B);
            }
        } else {
            k = obj->unk5C < d - 0xF ? (d - obj->unk5C) * 3 + 0x21 : 0x21;
            if (func_8013DDA8(obj, k) != 0) {
                break;
            }
            func_8013DE0C(obj, 0x190, 0xC8);
        }
        func_8013DEA8(obj);
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            obj->unk80 = 4;
            obj->unk7F = 0;
            obj->unk5C = obj->unk88[0].unk0;
        }
        break;
    case 4:
        func_8013DDA8(obj, 0x21);
        break;
    case 2:
        func_8013DF8C(obj);
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk0 + 0x23) {
            func_8013DF04(obj);
            obj->unk80 = 5;
            obj->unkA8 = 0x280;
        }
        break;
    case 5:
        func_8013E004(obj);
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            func_8013D850(obj);
            obj->unk80 = 1;
            obj->unk7F = 0;
            obj->unk5C = obj->unk88[0].unk0;
        }
        break;
    }
}
