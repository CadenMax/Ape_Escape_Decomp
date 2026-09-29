#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Obj {
    char pad0[0x44];
    s16 unk44;
    s16 unk46;
    char pad48[0x5C - 0x48];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Entry *unk88;
    char pad8C[0x94 - 0x8C];
    u8 unk94[0xC];
    s16 unkA0;
    char padA2[0xB0 - 0xA2];
    s16 unkB0;
    char padB2[0xC8 - 0xB2];
    u8 unkC8;
    char padC9[0xDC - 0xC9];
    u8 unkDC;
    char padDD[0xE0 - 0xDD];
    u32 unkE0;
} Obj;

extern void func_801401F4();
extern void func_80058154(Obj *, s32);
extern s32 func_80140730(Obj *);
extern void func_80140694(Obj *);
extern s32 func_801406FC(Obj *);
extern void Obj_PlaySE_80055424(Obj *, s32);
extern s32 Obj_Countdown_800558AC(Obj *, s32);
extern void func_80140380(Obj *, void *, s32);
extern void func_801403E8(Obj *);
extern void func_80140598(Obj *);

void func_80140800(Obj *obj) {
    if (!((obj->unkE0 >> 3) & 1)) {
        obj->unkA0 = 100;
        obj->unkB0 = 0x5B;
        obj->unk44 = 0xC8;
        obj->unk46 = 0xC8;
        obj->unkE0 = (obj->unkE0 & 0xFF3FFFFF) | 0x800000;
        obj->unkDC = 4;
        obj->unkE0 &= ~0x1000;
        obj->unkC8 = 6;
        obj->unkE0 = (obj->unkE0 & 0xFCFFFFFF) | 0x2000000;
        func_801401F4();
        obj->unk80 = 1;
        obj->unk7F = 0;
        obj->unk5C = obj->unk88[0].unk0;
        obj->unkE0 |= 8;
    }
    func_80058154(obj, obj->unk44);
    if (func_80140730(obj) != 0) {
        return;
    }
    func_80140694(obj);
    switch (obj->unk80) {
    case 1:
        if (func_801406FC(obj) != 0) {
            obj->unk80 = 2;
            obj->unk7F = 1;
            obj->unk5C = obj->unk88[1].unk0;
            Obj_PlaySE_80055424(obj, 0x5C);
        }
        break;
    case 2:
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            obj->unk80 = 3;
            obj->unk7F = 2;
            obj->unk5C = obj->unk88[2].unk0;
            Obj_Countdown_800558AC(obj, 0x90);
        }
        break;
    case 3:
        func_80140380(obj, obj->unk94, 0xA2);
        func_801403E8(obj);
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            func_80140598(obj);
            obj->unk80 = 4;
            Obj_Countdown_800558AC(obj, 0x1E);
        }
        break;
    case 4:
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            if (func_801406FC(obj) != 0) {
                obj->unk80 = 3;
                Obj_Countdown_800558AC(obj, 0x90);
            } else {
                obj->unk80 = 5;
                obj->unk7F = 3;
                obj->unk5C = obj->unk88[3].unk0;
                Obj_PlaySE_80055424(obj, 0x5C);
            }
        }
        break;
    case 5:
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            obj->unk80 = 1;
            obj->unk7F = 0;
            obj->unk5C = obj->unk88[0].unk0;
        }
        break;
    }
}
