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
    char pad48[0x5C - 0x48];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Entry *unk88;
    char pad8C[0x8F - 0x8C];
    u8 unk8F;
    char pad90[0x94 - 0x90];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    char pad9A[0xA0 - 0x9A];
    s16 unkA0;
    char padA2[0xB0 - 0xA2];
    s16 unkB0;
    char padB2[0xC8 - 0xB2];
    u8 unkC8;
    char padC9[2];
    s8 unkCB;
    char padCC;
    u8 unkCD;
    char padCE[0xDC - 0xCE];
    u8 unkDC;
    char padDD[0xE0 - 0xDD];
    u32 unkE0;
} Obj;

extern void func_80058154(Obj *, s32);
extern void func_801413F8(Obj *);
extern void func_80141504(Obj *);
extern void func_801412C4(Obj *);
extern void func_801413AC(Obj *, s32);
extern s32 func_800572EC(Obj *);
extern s32 func_80058240(Obj *, s32, s16, s16, s16, s32, s32);
extern void Obj_ApplyVelocity_80055510(Obj *);
void func_80141588(Obj *obj) {
    if (!((obj->unkE0 >> 3) & 1)) {
        obj->unkA0 = 100;
        obj->unkB0 = 0x5B;
        obj->unkCD = 1;
        obj->unk44 = 0x5A;
        obj->unk46 = 0xA0;
        obj->unkC8 = 5;
        obj->unkDC = 1;
        obj->unk80 = 1;
        obj->unk7F = 0;
        obj->unk5C = obj->unk88[0].unk0;
        obj->unk5C = obj->unk88[obj->unk7F].unk0 + (obj->unkCB * 17) % (obj->unk88[obj->unk7F].unk2 - obj->unk88[obj->unk7F].unk0);
        obj->unkE0 |= 8;
    }
    func_80058154(obj, obj->unk44);
    switch (obj->unk80) {
    case 1:
        func_801413F8(obj);
        func_80141504(obj);
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            obj->unk80 = 2;
            obj->unk7F = 2;
            obj->unk5C = obj->unk88[2].unk0;
        }
        break;
    case 2:
        func_80141504(obj);
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk0 + 7) {
            func_801412C4(obj);
        }
        break;
    case 3:
        if (++obj->unk8F == 2) {
            func_801413AC(obj, 0x68);
        }
        if (func_800572EC(obj) != 0) {
            obj->unk80 = 4;
            obj->unk96 = 0;
            obj->unk94 >>= 1;
            obj->unk98 >>= 1;
            func_801413AC(obj, 0x47);
        }
        if (obj->unk88[obj->unk7F].unk0 + 0x1E < obj->unk5C) {
            func_80058240(obj, 0x6E, obj->unk24, obj->unk28 - 0x50, obj->unk2C, 0xA01, 0x203);
        }
        break;
    case 4:
        Obj_ApplyVelocity_80055510(obj);
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            obj->unk80 = 1;
            obj->unk7F = 0;
            obj->unk5C = obj->unk88[0].unk0;
        }
        break;
    }
}
