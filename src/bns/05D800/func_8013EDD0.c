#include "ctx.h"

typedef struct Ent {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u8 pad6[0x24];
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ u8 pad2C[6];
    /* 0x32 */ s16 unk32;
    /* 0x34 */ u8 pad34[4];
} Ent;

typedef struct Obj {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 state;
    /* 0x04 */ s16 index;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
} Obj;

typedef struct Glob {
    /* 0x0000 */ u8 pad0[0x8134];
    /* 0x8134 */ u8 unk8134;
    /* 0x8135 */ u8 pad8135[0x8214 - 0x8135];
    /* 0x8214 */ Ent *unk8214;
    /* 0x8218 */ u8 pad8218[0x8260 - 0x8218];
    /* 0x8260 */ SVECTOR unk8260;
} Glob;

typedef struct Player {
    u8 pad0[0x24];
    u16 unk24;
    u16 pad26;
    u16 unk28;
    u16 pad2A;
    u16 unk2C;
} Player;

extern Glob D_800EC410;
extern Player D_800EC2A0_player;
extern u8 D_800E69C8;

extern s32 func_80046638(s32, s32, s32);
extern s32 func_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void func_80087C0C(s32, s32, s32, Ent *);

s32 func_8013EDD0(Obj *arg0) {
    Ent *ent;
    SVECTOR pos;
    s32 t;

    ent = &D_800EC410.unk8214[arg0->index];
    switch (arg0->state) {
    case 0:
        if (ent->unk32 >= arg0->unkA * 2 + 1) {
            t = -ent->unk2A;
            ent->unk2A = t;
            arg0->state = 2;
        }
        break;
    case 2:
        if (ent->unk32 == 1) {
            t = -ent->unk2A;
            ent->unk2A = t;
            arg0->state = 0;
        }
        break;
    }
    if (D_800EC410.unk8134 == 0x18 || D_800E69C8 == 1) {
        pos = D_800EC410.unk8260;
    } else {
        pos.vx = D_800EC2A0_player.unk24;
        pos.vy = D_800EC2A0_player.unk28;
        pos.vz = D_800EC2A0_player.unk2C;
    }
    if (func_80046638(pos.vx - ent->unk0, pos.vy - ent->unk2, pos.vz - ent->unk4) < 0x1800) {
        if (arg0->unk16 < 0) {
            arg0->unk16 = func_800879B8(1, 0x7D);
        } else {
            func_80087C0C(0x7D, arg0->unk16, 0x1800, ent);
        }
    } else if (arg0->unk16 >= 0) {
        Sound_StopSE_80088144(0x7D, arg0->unk16);
        arg0->unk16 = -1;
    }
    return 0;
}
