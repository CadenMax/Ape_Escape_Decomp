#include "ctx.h"

typedef struct Obj {
    /* 0x000 */ s8 pad0[0xA];
    /* 0x00A */ s16 unkA;
    /* 0x00C */ s16 unkC;
    /* 0x00E */ s16 unkE;
    /* 0x010 */ s16 unk10;
    /* 0x012 */ s8 pad12[2];
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s32 unk20;
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ s32 unk2C;
    /* 0x030 */ s32 unk30;
    /* 0x034 */ s16 unk34;
    /* 0x036 */ s16 unk36;
    /* 0x038 */ s16 unk38;
    /* 0x03A */ s16 unk3A;
    /* 0x03C */ s16 unk3C;
    /* 0x03E */ s16 unk3E;
    /* 0x040 */ s16 unk40;
    /* 0x042 */ s16 unk42;
    /* 0x044 */ s16 unk44;
    /* 0x046 */ s16 unk46;
    /* 0x048 */ s8 pad48[0x214 - 0x48];
    /* 0x214 */ SVECTOR unk214[17];
    /* 0x29C */ MATRIX unk29C;
    /* 0x2BC */ MATRIX unk2BC;
    /* 0x2DC */ SVECTOR unk2DC[2];
    /* 0x2EC */ SVECTOR unk2EC[2];
    /* 0x2FC */ SVECTOR unk2FC[2];
    /* 0x30C */ s8 pad30C[0x324 - 0x30C];
    /* 0x324 */ s16 unk324;
    /* 0x326 */ s16 unk326;
    /* 0x328 */ s16 unk328;
    /* 0x32A */ s16 unk32A;
    /* 0x32C */ s8 pad32C[4];
    /* 0x330 */ s16 unk330;
    /* 0x332 */ s8 pad332[0x36E - 0x332];
    /* 0x36E */ s16 unk36E;
    /* 0x370 */ s16 unk370;
    /* 0x372 */ s16 unk372[2];
    /* 0x376 */ s16 unk376[2];
    /* 0x37A */ s16 unk37A[2];
    /* 0x37E */ s16 unk37E[8];
    /* 0x38E */ s16 unk38E[8];
    /* 0x39E */ s16 unk39E;
    /* 0x3A0 */ s8 pad3A0[0x770 - 0x3A0];
    /* 0x770 */ s16 unk770;
    /* 0x772 */ s16 unk772;
    /* 0x774 */ s16 unk774;
    /* 0x776 */ s16 unk776;
} Obj;

extern MATRIX D_8012CC88;

void Boxing_ResetBoxerState_80104DC8(Obj *arg0) {
    s16 i;

    arg0->unkA = arg0->unkC = 0;
    arg0->unkE = arg0->unk10 = 0;
    arg0->unk14 = arg0->unk18 = 0;
    arg0->unk1C = arg0->unk20 = 0;
    arg0->unk24 = arg0->unk28 = 0;
    arg0->unk2C = arg0->unk30 = 0;
    arg0->unk34 = arg0->unk36 = arg0->unk38 = 0;
    arg0->unk3A = arg0->unk3C = arg0->unk3E = 0;
    arg0->unk40 = arg0->unk42 = 0;
    arg0->unk44 = arg0->unk46 = 0;
    arg0->unk29C = D_8012CC88;
    arg0->unk2BC = D_8012CC88;

    for (i = 0; i < 2; i++) {
        arg0->unk2DC[i].vx = arg0->unk2DC[i].vy = arg0->unk2DC[i].vz = 0;
        arg0->unk2EC[i] = arg0->unk2DC[i];
        arg0->unk2FC[i] = arg0->unk2DC[i];
    }

    for (i = 0; i < 17; i++) {
        arg0->unk214[i].vx = 0;
        arg0->unk214[i].vy = 0;
        arg0->unk214[i].vz = 0;
    }

    arg0->unk324 = 0;
    arg0->unk326 = 0;
    arg0->unk328 = 0;
    arg0->unk32A = 0;
    arg0->unk330 = 0;
    arg0->unk36E = arg0->unk370 = 0;

    for (i = 0; i < 2; i++) {
        arg0->unk372[i] = 0;
        arg0->unk376[i] = 0;
        arg0->unk37A[i] = 0;
    }

    for (i = 0; i < 8; i++) {
        arg0->unk37E[i] = arg0->unk38E[i] = 0;
    }

    arg0->unk39E = 0;
    arg0->unk770 = arg0->unk772 = arg0->unk774 = arg0->unk776 = 0;
}
