#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Actor {
    /* 0x00 */ char pad0[0x24];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ char pad30[0x5C - 0x30];
    /* 0x5C */ u16 unk5C;
    /* 0x5E */ char pad5E[0x60 - 0x5E];
    /* 0x60 */ s16 unk60;
    /* 0x62 */ s16 unk62;
    /* 0x64 */ s16 unk64;
    /* 0x66 */ char pad66[0x7F - 0x66];
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ u8 unk80;
    /* 0x81 */ char pad81[0x88 - 0x81];
    /* 0x88 */ Entry *unk88;
    /* 0x8C */ char pad8C[2];
    /* 0x8E */ u8 unk8E;
    /* 0x8F */ char pad8F;
    /* 0x90 */ s16 *unk90;
    /* 0x94 */ char pad94[0xA0 - 0x94];
    /* 0xA0 */ s16 unkA0;
    /* 0xA2 */ char padA2[0xAE - 0xA2];
    /* 0xAE */ s16 unkAE;
    /* 0xB0 */ s16 unkB0;
    /* 0xB2 */ char padB2[0xE0 - 0xB2];
    /* 0xE0 */ u32 unkE0;
} Actor;

extern u16 D_800AE9D0;
extern s32 D_80141BA8[];

extern void Obj_TurnToward_8005687C(Actor *, s16, s16, s32, s32);
extern s32 func_8013E044(Actor *);
extern void func_8013DE8C(Actor *);
extern void func_8013DF50(Actor *);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);

void func_8013E0D0(Actor *arg0) {
    s16 *p;
    s16 *q;
    u32 r;
    Entry *e;

    if (((arg0->unkE0 >> 3) & 1) == 0) {
        arg0->unkA0 = 0x32;
        arg0->unkB0 = 0x16;
        e = arg0->unk88;
        do { do { do { do { p = arg0->unk90; } while (0); } while (0); } while (0); } while (0);
        arg0->unk8E = 0;
        arg0->unk7F = 0;
        arg0->unk5C = e->unk0;
        arg0->unk24 = p[0];
        arg0->unk28 = p[1];
        arg0->unk2C = p[2];
        q = arg0->unk90;
        Obj_TurnToward_8005687C(arg0, q[4] - arg0->unk24, q[6] - arg0->unk2C, 0, arg0->unkB0);
        arg0->unkE0 |= 8;
    }
    switch (arg0->unk80) {
    case 1:
        if (func_8013E044(arg0)) {
            arg0->unk80 = 2;
            arg0->unk7F = 1;
            arg0->unk5C = arg0->unk88[1].unk0;
        }
        break;
    case 2:
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 3;
            arg0->unk7F = 2;
            arg0->unk5C = arg0->unk88[2].unk0;
        }
        break;
    case 3:
        func_8013DE8C(arg0);
        func_8013DF50(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            { s32 *tb = D_80141BA8; r = D_800AE9D0 * 5 + 1; D_800AE9D0 = r; Obj_PlaySE_80055424(arg0, tb[(r >> 8) & 1]); }
            D_800AE9D0 = D_800AE9D0 * 5 + 1;
            Obj_Countdown_800558AC(arg0, (D_800AE9D0 >> 11) + 0x1E);
        }
        break;
    case 4:
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 5;
            arg0->unk7F = 0;
            arg0->unk5C = arg0->unk88->unk0;
            Obj_TurnToward_8005687C(arg0, -arg0->unk60, -arg0->unk64, 0, arg0->unkB0);
        }
        break;
    case 5:
        if (arg0->unkAE == 0) {
            arg0->unk80 = 1;
        }
        break;
    }
}
