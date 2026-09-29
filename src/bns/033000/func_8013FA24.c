#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Obj {
    char pad0[0x44];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x50 - 0x4C];
    u32 unk50;
    char pad54[0x5C - 0x54];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Entry *unk88;
    char pad8C[0xA0 - 0x8C];
    s16 unkA0;
    char padA2[0xC8 - 0xA2];
    u8 unkC8;
    char padC9[0xCF - 0xC9];
    u8 unkCF;
    char padD0[0xE0 - 0xD0];
    u32 unkE0;
} Obj;

extern u16 D_800AE9D2;
extern void func_80058154(Obj *, s32);
extern void func_80056E70(Obj *, s32, s32);
extern void Obj_PlaySE_80055424(Obj *, s32);

void func_8013FA24(Obj *obj) {
    u16 t;

    if (!((obj->unkE0 >> 3) & 1)) {
        obj->unk4A = -0x3EFF;
        obj->unk46 = 0xDC;
        obj->unk44 = 0x78;
        obj->unkA0 = 0x96;
        obj->unk48 = 0;
        obj->unk7F = 0;
        obj->unkE0 &= ~1;
        obj->unkC8 = 0x10;
        obj->unkE0 &= ~0x1000;
        obj->unk5C = obj->unk88[0].unk0;
        obj->unkE0 |= 8;
    }
    func_80058154(obj, obj->unk44);
    if ((obj->unk50 >> 28) == 0xB && obj->unk7F != 4) {
        obj->unkE0 &= ~1;
        func_80056E70(obj, 2, 4);
        Obj_PlaySE_80055424(obj, 0x15);
    }
    if (obj->unk80 == 1) {
        switch (obj->unkCF) {
        case 1:
            if (!(obj->unkE0 & 1)) {
                obj->unkE0 |= 1;
                func_80056E70(obj, 2, 6);
            } else {
                obj->unkE0 &= ~1;
                func_80056E70(obj, 2, 4);
            }
            break;
        case 3:
            t = D_800AE9D2 * 5 + 1;
            D_800AE9D2 = t;
            func_80056E70(obj, 2, (s32)(((t >> 8) * 5U) >> 7) < 5 ? 1 : 3);
            break;
        }
    }
    obj->unkCF = 0;
    if (obj->unk80 == 2) {
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            obj->unk80 = 1;
            if (obj->unk7F == 4) {
                obj->unk7F = 5;
                obj->unk5C = obj->unk88[5].unk0;
            } else {
                obj->unk7F = 0;
                obj->unk5C = obj->unk88[0].unk0;
            }
        }
    }
}
