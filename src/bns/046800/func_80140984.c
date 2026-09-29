#include "ctx.h"

typedef struct AnimEntry {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
} AnimEntry;

typedef struct Entity {
    /* 0x00 */ char pad0[0x24];
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u16 unk26;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ u16 unk2C;
    /* 0x2E */ char pad2E[0x44 - 0x2E];
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 unk46;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ s16 unk4A;
    /* 0x4C */ char pad4C[0x5C - 0x4C];
    /* 0x5C */ u16 unk5C;
    /* 0x5E */ char pad5E[0x7F - 0x5E];
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ u8 unk80;
    /* 0x81 */ char pad81[0x88 - 0x81];
    /* 0x88 */ AnimEntry *unk88;
    /* 0x8C */ char pad8C[0x8F - 0x8C];
    /* 0x8F */ u8 unk8F;
    /* 0x90 */ char pad90[0x9C - 0x90];
    /* 0x9C */ u16 unk9C;
    /* 0x9E */ char pad9E[0xA0 - 0x9E];
    /* 0xA0 */ s16 unkA0;
    /* 0xA2 */ char padA2[0xA8 - 0xA2];
    /* 0xA8 */ s16 unkA8;
    /* 0xAA */ char padAA[0xB0 - 0xAA];
    /* 0xB0 */ s16 unkB0;
    /* 0xB2 */ char padB2[0xBC - 0xB2];
    /* 0xBC */ s16 unkBC;
    /* 0xBE */ s16 unkBE;
    /* 0xC0 */ s16 unkC0;
    /* 0xC2 */ char padC2[0xCD - 0xC2];
    /* 0xCD */ u8 unkCD;
    /* 0xCE */ char padCE[0xDC - 0xCE];
    /* 0xDC */ u8 unkDC;
    /* 0xDD */ char padDD[0xE0 - 0xDD];
    /* 0xE0 */ u32 unkE0;
} Entity;

typedef struct Target {
    /* 0x00 */ char pad0[0x24];
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u16 unk26;
    /* 0x28 */ u16 unk28;
    /* 0x2A */ u16 unk2A;
    /* 0x2C */ u16 unk2C;
} Target;

extern Target D_800EC2A0_player;

extern void func_80055F3C(Entity *, s32);
extern void func_80058154(Entity *, s16);
extern s32 func_80140900(Entity *);
extern void func_80055E8C(Entity *, s32);
extern void func_80055BBC(Entity *, s32);
extern void func_801406F8(Entity *);
extern s32 Obj_Countdown_800558AC(Entity *, s32);
extern s32 func_800567D8(Entity *, s32, s32, s32);
extern void func_801406A8(Entity *);
extern void Obj_TurnToward_8005687C(Entity *, s16, s16, s32, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);
extern void func_801407DC(Entity *);
extern s16 func_80056C78(Entity *, s32, s32, s32);
extern void func_8014061C(Entity *);
extern void func_80140718(Entity *);
extern void func_80054240(Entity *);

void func_80140984(Entity *arg0) {
    s32 temp;
    u8 idx;

    if (!((arg0->unkE0 >> 3) & 1)) {
        arg0->unkA0 = 0x32;
        arg0->unkB0 = 0x5B;
        arg0->unk44 = 0x3C;
        arg0->unk48 = 0x201;
        arg0->unk4A = -0x7EFD;
        arg0->unk46 = 0x64;
        arg0->unkCD = 1;
        arg0->unkDC = 1;
        temp = arg0->unk9C - 0xC8;
        arg0->unk9C = temp;
        arg0->unk28 = (s16) temp;
        arg0->unk7F = 0;
        arg0->unkE0 &= ~0x1000;
        arg0->unk5C = arg0->unk88->unk0;
        func_80055F3C(arg0, 8);
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (func_80140900(arg0) != 0) {
        return;
    }
    switch (arg0->unk80) {
    case 1:
        func_80055E8C(arg0, 8);
        func_80055BBC(arg0, 8);
        func_801406F8(arg0);
        if ((Obj_Countdown_800558AC(arg0, -1) == 0) && (func_800567D8(arg0, 0x168, -0x1000, 0x400) != 0)) {
            func_801406A8(arg0);
        }
        break;
    case 2:
        Obj_TurnToward_8005687C(arg0, (s16) (D_800EC2A0_player.unk24 - arg0->unk24), (s16) (D_800EC2A0_player.unk2C - arg0->unk2C), 0, 0x1000);
        if ((s32) arg0->unk5C >= (s32) (arg0->unk88[arg0->unk7F].unk2 - 0xA)) {
            arg0->unk80 = 3;
            arg0->unkA8 = 0;
            arg0->unkE0 |= 0x10000;
            arg0->unkBC = D_800EC2A0_player.unk24;
            arg0->unkC0 = D_800EC2A0_player.unk2C;
            arg0->unkBE = D_800EC2A0_player.unk28 - 0xC8;
            arg0->unk8F = 0;
        }
        break;
    case 3:
        if (arg0->unk8F < 3) {
            arg0->unk8F = arg0->unk8F + 1;
            if (arg0->unk8F == 3) {
                Obj_PlaySE_80055424(arg0, 0xA6);
            }
        }
        func_801407DC(arg0);
        if (func_80056C78(arg0, 0, 0, 0) < arg0->unk28) {
            func_8014061C(arg0);
        } else {
            idx = arg0->unk7F;
            if (((u32) arg0->unk5C >= (u32) arg0->unk88[idx].unk2) && (idx == 2)) {
                arg0->unk7F = 4;
                arg0->unk5C = arg0->unk88[4].unk0;
            }
        }
        break;
    case 4:
        func_80140718(arg0);
        break;
    }
    func_80054240(arg0);
}
