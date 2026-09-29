#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Obj {
    char pad0[0x50];
    u32 unk50;
    char pad54[0x5C - 0x54];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    char pad82[0x88 - 0x82];
    Entry *unk88;
    char pad8C[0xC9 - 0x8C];
    u8 unkC9;
    char padCA[0xCE - 0xCA];
    u8 unkCE;
    char padCF[0xE0 - 0xCF];
    u32 unkE0;
} Obj;

extern s32 D_80140D40;
extern u32 D_80140D2C;
extern s32 D_80140CF4;
extern s32 D_80140D44;

extern void func_80052600(Obj *);
extern void func_80052884(Obj *);
extern void Obj_PlaySE_80055424(Obj *, s32);
extern void func_80052058(Obj *, s32);
extern void func_8013E83C(Obj *);
extern void func_8013E88C(Obj *);
extern void func_8013E7C8(Obj *);
void func_8013E8CC(Obj *obj) {
    if (D_80140D40 != 0 && (D_80140D2C >> 28) == 0xB) {
        obj->unk50 = D_80140D2C;
        func_80052600(obj);
        func_80052884(obj);
        Obj_PlaySE_80055424(obj, 0xAD);
        obj->unk50 = 0;
        if (obj->unk81 < 13) {
            D_80140CF4 = 5;
        }
        if (obj->unk81 == 0) {
            obj->unk7F = 0xB;
            obj->unk5C = obj->unk88[0xB].unk0;
        } else if (obj->unk80 == 4 || obj->unk80 == 5) {
            obj->unk7F = 9;
            obj->unk5C = obj->unk88[9].unk0;
            obj->unkCE = 10;
        } else if (obj->unk80 == 6 || obj->unk80 == 7) {
            obj->unk7F = 1;
            obj->unk5C = obj->unk88[1].unk0;
            obj->unkCE = 0;
        } else {
            obj->unk7F = 1;
            obj->unk5C = obj->unk88[1].unk0;
            obj->unkCE = 4;
        }
        D_80140D40 = 0;
        func_80052058(obj, 0xA5);
    } else if ((obj->unkE0 >> 20) & 1) {
        obj->unkE0 &= 0xFFEFFFFF;
        func_80052058(obj, 0x56);
        if (obj->unk81 == 0) {
            func_8013E83C(obj);
            func_8013E88C(obj);
        } else if (obj->unk80 == 4 || obj->unk80 == 5) {
            obj->unk80 = 5;
            obj->unkC9 = 0;
        } else if (obj->unk80 == 6 || obj->unk80 == 7) {
            D_80140D44 = 30;
        } else {
            func_8013E7C8(obj);
        }
    }
    if (D_80140D44 != 0) {
        if (--D_80140D44 == 0) {
            D_80140D40 = 1;
        }
    }
}
