#include "ctx.h"

typedef struct {
    u16 a, b;
} Key;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x14];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x10];
    u16 unk5C;
    u8 pad5E[0x21];
    u8 unk7F;
    u8 unk80;
    u8 pad81[7];
    Key *unk88;
    u8 pad8C[0xA];
    u16 unk96;
    u8 pad98[4];
    s16 unk9C;
    u8 pad9E[2];
    s16 unkA0;
    u8 padA2[0xE];
    s16 unkB0;
    u8 padB2[2];
    s32 unkB4;
    u8 padB8[0x15];
    u8 unkCD;
    u8 padCE[0xE];
    u8 unkDC;
    u8 padDD[3];
    u32 unkE0;
} Obj;

extern void func_80058154(Obj *, s32);
extern s32 func_80141D64(Obj *);
extern s32 func_80058240(Obj *, s32, s16, s16, s16, s16, s16);
extern s16 func_80056400(Obj *, s32);
extern void Obj_PlaySE_80055424(Obj *, s32);
extern void func_80141F38(Obj *);
extern void func_80141DDC(Obj *);
extern void func_80141EB8(Obj *);
void func_80141FDC(Obj *obj) {
    if (!((obj->unkE0 >> 3) & 1)) {
        obj->unk48 = 1;
        obj->unkA0 = 0x32;
        obj->unkB0 = 0x5B;
        obj->unk4A = -0x7DFD;
        obj->unk44 = 0x58;
        obj->unk46 = 0x114;
        obj->unkCD = 4;
        obj->unkDC = 0;
        obj->unk80 = 1;
        obj->unk7F = 0;
        obj->unk5C = obj->unk88[0].a;
        obj->unk28 = obj->unk9C + 0x100;
        obj->unkE0 |= 8;
    }
    func_80058154(obj, obj->unk44);
    switch (obj->unk80) {
    case 1:
        if (func_80141D64(obj)) {
            obj->unk80 = 2;
            obj->unk7F = 1;
            obj->unk5C = obj->unk88[1].a;
            obj->unk96 = 4;
            obj->unkB4 = func_80058240(obj, 1, obj->unk24, obj->unk28, obj->unk2C, obj->unk48, obj->unk4A);
        }
        break;
    case 2:
        if (func_80056400(obj, 0) == 0) {
            obj->unk80 = 3;
            obj->unk7F = 2;
            obj->unk5C = obj->unk88[2].a;
            Obj_PlaySE_80055424(obj, 0xA2);
        }
        obj->unk96 += 6;
        if (obj->unk7F == 1 && obj->unk5C == obj->unk88[obj->unk7F].b) {
            obj->unk7F = 2;
            obj->unk5C = obj->unk88[2].a;
        }
        break;
    case 3:
        func_80141F38(obj);
        func_80141DDC(obj);
        func_80141EB8(obj);
        break;
    case 4:
        if (obj->unk5C >= obj->unk88[obj->unk7F].b) {
            obj->unk80 = 3;
            obj->unk7F = 2;
            obj->unk5C = obj->unk88[2].a;
        }
        break;
    }
}
