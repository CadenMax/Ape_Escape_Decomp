#include "ctx.h"
#include "player.h"

typedef struct SubB {
    u8 pad0[0xC];
    u16 unkC;
} SubB;

typedef struct Actor {
    u8 pad0[0x24];
    u16 unk24;
    u8 pad26[0x2C - 0x26];
    u16 unk2C;
    u8 pad2E[0x5C - 0x2E];
    s16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 pad81[0x88 - 0x81];
    SubB *unk88;
    u8 pad8C[0x9A - 0x8C];
    s16 unk9A;
    u8 pad9C[0x9E - 0x9C];
    s16 unk9E;
    u8 padA0[0xA4 - 0xA0];
    s16 unkA4;
    u8 padA6[0xAA - 0xA6];
    s16 unkAA;
    s16 unkAC;
    s16 unkAE;
    s16 unkB0;
    s16 unkB2;
} Actor;

extern Player D_800EC2A0_player;

extern void Obj_TurnToward_8005687C(Actor *, s16, s16, s32, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void func_80052058(Actor *, s32);

void func_8013FF1C(Actor *arg0) {
    s32 temp;
    s32 rem;
    s32 diff;

    Obj_TurnToward_8005687C(arg0, (s16) (D_800EC2A0_player.posX - arg0->unk24),
                  (s16) (D_800EC2A0_player.posZ - arg0->unk2C), 0, arg0->unkB0);

    if (arg0->unkAE != 0) {
        temp = (arg0->unkAC + arg0->unkB2) + 0x1000;
        rem = temp % 0x1000;
        diff = arg0->unkAA - rem;
        if (diff >= 0) {
            if (diff < 0x2AB) {
            } else {
                goto clear;
            }
        } else if ((rem - arg0->unkAA) >= 0x2AB) {
clear:
            arg0->unkAE = 0;
        }
    }

    if (Player_WithinXZ_80057114(arg0->unk9A, arg0->unk9E, arg0->unkA4) == 0) {
        arg0->unk80 = 7;
        if (arg0->unk7F != 0) {
            arg0->unk7F = 3;
            arg0->unk5C = arg0->unk88->unkC;
        }
        arg0->unkB0 = 0x16;
        func_80052058(arg0, 0x52);
    }
}
