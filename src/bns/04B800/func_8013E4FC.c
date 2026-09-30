#include "ctx.h"
#include "player.h"

typedef struct Actor {
    char pad00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x30];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char pad66[0x2E];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    char pad9A[0xE];
    s16 unkA8;
    s16 unkAA;
    s16 unkAC;
    s16 unkAE;
    char padB0[0x2D];
    s8 unkDD;
    char padDE[0x2];
    s32 unkE0;
} Actor;

extern Player D_800EC2A0_player;

extern s32 func_80046638(s32 x, s32 y, s32 z);
extern void Obj_PlaySE_80055424(Actor *actor, s32 arg1);

void func_8013E4FC(Actor *actor) {
    s32 var_v1;

    actor->unk96 = -(actor->unkA8 + 7) * 11;
    if (actor->unkA8 != 0) {
        var_v1 = func_80046638(D_800EC2A0_player.posX - actor->unk24, 0, D_800EC2A0_player.posZ - actor->unk2C) / 22;
    } else {
        var_v1 = 0x11;
    }
    actor->unkAE = 0;
    actor->unkDD = 0;
    actor->unkE0 = (actor->unkE0 | 0x400) & ~0x20;
    actor->unk94 = (actor->unk60 * var_v1) >> 12;
    actor->unk98 = (actor->unk64 * var_v1) >> 12;
    Obj_PlaySE_80055424(actor, 0x68);
}
