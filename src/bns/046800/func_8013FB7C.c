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
    s16 unk5E;
    char pad60[0x74 - 0x60];
    s32 unk74;
    char pad78[0x7D - 0x78];
    u8 unk7D;
    char pad7E;
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    char pad82[0x88 - 0x82];
    Entry *unk88;
    char pad8C[0x8F - 0x8C];
    u8 unk8F;
    char pad90[0xA0 - 0x90];
    s16 unkA0;
    char padA2[0xB0 - 0xA2];
    s16 unkB0;
    char padB2[0xCB - 0xB2];
    s8 unkCB;
    char padCC[0xDE - 0xCC];
    u8 unkDE;
    char padDF[0xE0 - 0xDF];
    u32 unkE0;
} Obj;

typedef struct {
    u32 frame;
} Gfx;

extern Gfx D_800EC410;
extern s32 D_80141868;
extern u16 D_800AE9D2;

extern s32 func_80057160(Obj *, s32, s32);
extern void func_80056BE4(s32, s32, s32);
extern void func_80058154(Obj *, s32);
extern void func_8013FB40(Obj *);
extern void func_8005698C(Obj *);
extern s32 func_8013FA50(Obj *);
extern s32 Obj_Countdown_800558AC(Obj *, s32);
extern s32 func_8005656C(Obj *, s32, s32, s32, s32);
extern void func_8013F878(Obj *, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void func_8013F790(Obj *);

#define RAND1() (t = D_800AE9D2 * 5 + 1, D_800AE9D2 = t, t >> 8)

void func_8013FB7C(Obj *obj) {
    SVECTOR v;
    u16 t;

    if (!((obj->unkE0 >> 3) & 1)) {
        obj->unkB0 = 0x16;
        obj->unk44 = 0xC8;
        obj->unk46 = 0x190;
        obj->unk7D = 0xA;
        obj->unkA0 = 0;
        obj->unkE0 &= ~0x1000;
        obj->unk81 = 0x14;
        obj->unkE0 |= 0x2000;
        obj->unk74 = func_80057160(obj, 1, 1);
        func_80056BE4(0x3B, 0, obj->unkCB);
        obj->unk80 = 1;
        obj->unk7F = 0;
        obj->unk5C = obj->unk88[0].unk0;
        obj->unkDE = 0;
        obj->unkE0 |= 8;
    }
    func_80058154(obj, obj->unk44);
    func_8013FB40(obj);
    switch (obj->unk80) {
    case 1:
        func_8005698C(obj);
        if (func_8013FA50(obj) == 0 && Obj_Countdown_800558AC(obj, -1) == 0 &&
            func_8005656C(obj, obj->unk24, obj->unk28, obj->unk2C, 0xC00) == 0) {
            obj->unk80 = 4;
            D_80141868 = 0;
        }
        break;
    case 4:
        func_8005698C(obj);
        if (func_8013FA50(obj) == 0 && D_80141868 != 0) {
            obj->unk80 = 2;
            obj->unk7F = 1;
            obj->unk5C = obj->unk88[1].unk0;
            obj->unk8F = 0;
        }
        break;
    case 2:
        func_8005698C(obj);
        func_8013F878(obj, obj->unk5C - obj->unk88[obj->unk7F].unk0 - 1);
        if (func_8013FA50(obj) == 0 && obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            if (++obj->unk8F >= 3) {
                obj->unk80 = 1;
                obj->unk7F = 0;
                obj->unk5C = obj->unk88[0].unk0;
                Obj_Countdown_800558AC(obj, 0x5A);
            }
        }
        break;
    case 3:
        obj->unk5E = 1;
        if (D_800EC410.frame % 40 < 5) {
            v.vx = (u16)obj->unk24 + (RAND1() - 0x80) * 2;
            v.vy = (u16)obj->unk28 - RAND1() - 0x64;
            v.vz = (u16)obj->unk2C + (RAND1() - 0x80) * 2;
            Effect_Spawn_80069918(7, &v);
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
    func_8013F790(obj);
}
