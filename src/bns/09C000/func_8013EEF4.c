#include "ctx.h"

typedef struct Actor {
    /* 0x00 */ u8 pad00[0x28];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ u8 pad2C[0x96 - 0x2C];
    /* 0x96 */ s16 unk96;
    /* 0x98 */ u8 pad98[0xA8 - 0x98];
    /* 0xA8 */ u16 unkA8;
    /* 0xAA */ u8 padAA[0xAE - 0xAA];
    /* 0xAE */ s16 unkAE;
    /* 0xB0 */ u8 padB0[0xE2 - 0xB0];
    /* 0xE2 */ u16 unkE2;
} Actor;

typedef struct Camera {
    /* 0x00 */ u8 pad00[0x24];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ u8 pad26[2];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s16 unk2C;
} Camera;

extern Camera D_800EC2A0_player;

extern void func_80056DE4(Actor *, s32, s32, s32);
extern void func_80055AC0(Actor *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Actor *);

void func_8013EEF4(Actor *arg0, s32 arg1, s32 arg2) {
    if ((arg0->unkE2 & 1) == arg1) {
        func_80056DE4(arg0, 0x32, 0xA, 0);
    }
    if (arg2 != 0) {
        func_80055AC0(arg0, D_800EC2A0_player.unk24, D_800EC2A0_player.unk2C, (s32) (arg0->unkA8 << 0x10) >> 0x13);
        arg0->unk96 = (s16) ((D_800EC2A0_player.unk28 - arg0->unk28) >> 2);
    } else {
        arg0->unk96 = 0;
        arg0->unkAE = 0;
    }
    Obj_ApplyVelocity_80055510(arg0);
}
