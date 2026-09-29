#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Obj {
    char pad0[0x24];
    s32 unk24;
    char pad28[0x44 - 0x28];
    s16 unk44;
    char pad46[0x5C - 0x46];
    u16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char pad66[0x7F - 0x66];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    char pad82[0x88 - 0x82];
    Entry *unk88;
    char pad8C[2];
    u8 unk8E;
    char pad8F[0x94 - 0x8F];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 unk9A;
    char pad9C[2];
    s16 unk9E;
    char padA0[0xA8 - 0xA0];
    s16 unkA8;
    s16 unkAA;
    s16 unkAC;
    char padAE[0xB0 - 0xAE];
    s16 unkB0;
    char padB2[0xC9 - 0xB2];
    u8 unkC9;
    char padCA[0xCF - 0xCA];
    u8 unkCF;
    char padD0[0xE0 - 0xD0];
    u32 unkE0;
} Obj;

extern s32 D_80141160;
extern s32 D_8014115C;
extern u16 D_800AE9D0;

extern void func_8013E320(Obj *);
extern void func_80058154(Obj *, s32);
extern void func_8013E2D8(Obj *);
extern void func_8013E1C4(Obj *);
extern void func_8013E010(Obj *);
extern void func_8013DDF8(Obj *);
extern void func_8013E284(Obj *);
extern void Obj_PlaySE_80055424(Obj *, s32);
extern s32 Obj_Countdown_800558AC(Obj *, s32);
extern void func_80056258(Obj *, s32, s32, s32, s32);
extern void func_8013E214(Obj *);
extern void func_8013DE98(Obj *);

#define ABS(x) ((x) < 0 ? -(x) : (x))

void func_8013E40C(Obj *obj) {
    u16 t;

    if (!((obj->unkE0 >> 3) & 1)) {
        func_8013E320(obj);
        obj->unkE0 |= 8;
    }
    func_80058154(obj, obj->unk44);
    func_8013E2D8(obj);
    func_8013E1C4(obj);
    func_8013E010(obj);
    func_8013DDF8(obj);
    if (obj->unk81 == 0) {
        obj->unk5E = 1;
    }
    switch (obj->unk80) {
    case 1:
        func_8013E284(obj);
        if (obj->unk81 == 0 && ABS(obj->unkAA - D_80141160) < 5) {
            obj->unk80 = 5;
        }
        break;
    case 2:
        if (obj->unk5C == obj->unk88[obj->unk7F].unk0 + 0x1E) {
            Obj_PlaySE_80055424(obj, 0xAF);
        }
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            obj->unk80 = 3;
            obj->unk7F = 1;
            obj->unk5C = obj->unk88[1].unk0;
            Obj_Countdown_800558AC(obj, 0xB4);
        }
        break;
    case 3:
        func_80056258(obj, obj->unk9A, obj->unk9E, D_8014115C, 7);
        func_8013E214(obj);
        if (Obj_Countdown_800558AC(obj, -1) == 0 && obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            obj->unk80 = 4;
            obj->unk7F = 4;
            obj->unk5C = obj->unk88[4].unk0;
            obj->unkA8 = 0x38;
        }
        break;
    case 4:
        if (obj->unkA8 != 0) {
            obj->unkA8--;
        }
        func_80056258(obj, obj->unk9A, obj->unk9E, D_8014115C, obj->unkA8 >> 3);
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            obj->unk80 = 1;
            obj->unk7F = 0;
            obj->unk5C = obj->unk88[0].unk0;
        }
        break;
    case 5:
        switch (obj->unk7F) {
        case 0:
            func_8013E284(obj);
            break;
        case 7:
            if (obj->unk5C == obj->unk88[7].unk0 + 0xA) {
                Obj_PlaySE_80055424(obj, 0xAF);
            }
            break;
        }
        if (obj->unk5C >= obj->unk88[obj->unk7F].unk2) {
            switch (obj->unk7F) {
            case 0:
                obj->unk7F = 6;
                obj->unk5C = obj->unk88[6].unk0;
                break;
            case 6:
                obj->unk7F = 5;
                obj->unk5C = obj->unk88[5].unk0;
                break;
            default:
                t = D_800AE9D0 * 5 + 1;
                D_800AE9D0 = t;
                if ((u16)((t >> 8) % 10U) < 4) {
                    obj->unk7F = 7;
                    obj->unk5C = obj->unk88[7].unk0;
                } else {
                    obj->unk7F = 5;
                    obj->unk5C = obj->unk88[5].unk0;
                }
                break;
            }
        }
        break;
    }
    func_8013DE98(obj);
}
