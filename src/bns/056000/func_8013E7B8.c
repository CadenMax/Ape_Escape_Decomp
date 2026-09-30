#include "ctx.h"
#include "player.h"

typedef struct Ent {
    char pad0[0x24];
    s32 unk24;
    char pad28[0x2C - 0x28];
    s32 unk2C;
    char pad30[0x60 - 0x30];
    s16 unk60;
    char pad62[0x64 - 0x62];
    s16 unk64;
    char pad66[0x94 - 0x66];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    char pad9A[0xA8 - 0x9A];
    s16 unkA8;
    char padAA[0xAE - 0xAA];
    s16 unkAE;
    char padB0[0xDD - 0xB0];
    u8 unkDD;
    char padDE[0xE0 - 0xDE];
    s32 unkE0;
} Ent;

extern Player D_800EC2A0_player;
extern s32 func_80046638(s32, s32, s32);
extern void Obj_PlaySE_80055424(Ent *, s32);

void func_8013E7B8(Ent *arg0) {
    s32 var_v1;

    arg0->unk96 = (s16) (-(arg0->unkA8 + 7) * 11);
    if (arg0->unkA8 != 0) {
        var_v1 = func_80046638(D_800EC2A0_player.posX - arg0->unk24, 0, D_800EC2A0_player.posZ - arg0->unk2C) / 22;
    } else {
        var_v1 = 0x11;
    }
    arg0->unkAE = 0;
    arg0->unkDD = 0;
    arg0->unkE0 = (arg0->unkE0 | 0x400) & ~0x20;
    arg0->unk94 = (s16) ((arg0->unk60 * var_v1) >> 12);
    arg0->unk98 = (s16) ((arg0->unk64 * var_v1) >> 12);
    Obj_PlaySE_80055424(arg0, 0x68);
}
