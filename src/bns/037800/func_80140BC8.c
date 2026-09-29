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
    s16 unk48;
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    u16 unk5C;
    char pad5E[0x7C - 0x5E];
    s8 unk7C;
    char pad7D[2];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Entry *unk88;
    char pad8C[2];
    u8 unk8E;
    char pad8F[0x94 - 0x8F];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    char pad9A[0xA0 - 0x9A];
    s16 unkA0;
    char padA2[0xAA - 0xA2];
    s16 unkAA;
    char padAC[0xB0 - 0xAC];
    s16 unkB0;
    char padB2[0xE0 - 0xB2];
    u32 unkE0;
} Obj;

typedef struct {
    u8 unk0;
    u8 unk1;
} Counter;

extern Counter D_800E7860;
extern u8 D_801426F8[];

extern void func_80058658(Obj *, s32);
extern void func_80058154(Obj *, s32);
extern s8 func_8008850C(s32, s32, s32 *);
extern void func_800585F0(Obj *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Obj *);
extern s32 func_80058240(Obj *, s32, s16, s16, s16, s32, s32);
extern void func_80140A70(Obj *);
extern void func_800A3820(void *, s32, s32);
extern void func_80070310(SVECTOR *, void *);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void func_800881F8(s32);
extern void Obj_PlaySE_80055424(Obj *, s32);
extern void func_80051EB8(Obj *, s32);
void func_80140BC8(Obj *obj) {
    SVECTOR b;
    SVECTOR a;
    s32 i;

    if (!((obj->unkE0 >> 3) & 1)) {
        obj->unkA0 = 0x190;
        obj->unkB0 = 0x5B;
        obj->unk46 = 0x320;
        obj->unk44 = 1;
        obj->unk4A = -0x7EFD;
        obj->unk48 = 1;
        obj->unk98 = 0;
        obj->unk96 = 0;
        obj->unk94 = 0;
        obj->unkAA = 0;
        obj->unkE0 &= ~0x1000;
        obj->unk8E = 1;
        obj->unkE0 &= ~0x40;
        func_80058658(obj, 0);
        obj->unk7F = 0;
        obj->unk5C = obj->unk88[0].unk0;
        obj->unkE0 |= 8;
    }
    func_80058154(obj, obj->unk44);
    switch (obj->unk80) {
    case 1:
        if (obj->unk8E == 2) {
            obj->unk7C = func_8008850C(0x707C, 0x1000, &obj->unk24);
            obj->unk80 = 2;
        }
    case 2:
        func_800585F0(obj, 0x3C, 0, 1);
        if (obj->unk8E >= 2 && obj->unk7F == 0 && obj->unk5C == obj->unk88[obj->unk7F].unk2) {
            obj->unk7F = 1;
            obj->unk5C = obj->unk88[1].unk0;
        }
        if (obj->unk8E == 0) {
            obj->unk80 = 3;
            break;
        }
        Obj_ApplyVelocity_80055510(obj);
        func_80058240(obj, 0x190, obj->unk24, obj->unk28 - 0x190, obj->unk2C, 0xA01, 0x200);
        if (!((obj->unkE0 >> 2) & 1)) {
            func_80140A70(obj);
        }
        break;
    case 3:
        func_800A3820(&a, 0, 8);
        a.vx = obj->unk24;
        a.vy = obj->unk28;
        a.vz = obj->unk2C;
        b = a;
        func_80070310(&b, D_801426F8);
        b.vy -= 0x80;
        for (i = 0; i < 9; i++) {
            Effect_Spawn_80069918(6, &b);
        }
        func_800881F8(obj->unk7C);
        Obj_PlaySE_80055424(obj, 0x4D);
        D_800E7860.unk1--;
        func_80051EB8(obj, 0);
        break;
    }
}
