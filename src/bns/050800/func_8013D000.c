#include "ctx.h"
#include "player.h"

typedef struct Unk8013D000 {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ u8 pad30[0x60 - 0x30];
    /* 0x60 */ s16 unk60;
    /* 0x62 */ s16 unk62;
    /* 0x64 */ s16 unk64;
    /* 0x66 */ u8 pad66[0x94 - 0x66];
    /* 0x94 */ s16 unk94;
    /* 0x96 */ s16 unk96;
    /* 0x98 */ s16 unk98;
    /* 0x9A */ u8 pad9A[0xA8 - 0x9A];
    /* 0xA8 */ s16 unkA8;
    /* 0xAA */ u8 padAA[0xAE - 0xAA];
    /* 0xAE */ s16 unkAE;
    /* 0xB0 */ u8 padB0[0xDD - 0xB0];
    /* 0xDD */ s8 unkDD;
    /* 0xDE */ u8 padDE[2];
    /* 0xE0 */ s32 unkE0;
} Unk8013D000;

extern Player D_800EC2A0_player;
extern s32 func_80046638(s32, s32, s32);
extern void Obj_PlaySE_80055424(Unk8013D000 *, s32);

void func_8013D000(Unk8013D000 *arg0) {
    s32 var_v1;

    arg0->unk96 = -(arg0->unkA8 + 7) * 11;
    if (arg0->unkA8 != 0) {
        var_v1 = func_80046638(D_800EC2A0_player.posX - arg0->unk24, 0, D_800EC2A0_player.posZ - arg0->unk2C) / 22;
    } else {
        var_v1 = 17;
    }
    arg0->unkAE = 0;
    arg0->unkDD = 0;
    arg0->unkE0 = (arg0->unkE0 | 0x400) & ~0x20;
    arg0->unk94 = (arg0->unk60 * var_v1) >> 12;
    arg0->unk98 = (arg0->unk64 * var_v1) >> 12;
    Obj_PlaySE_80055424(arg0, 0x68);
}
