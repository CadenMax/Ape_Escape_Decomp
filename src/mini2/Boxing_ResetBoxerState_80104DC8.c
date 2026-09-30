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

extern MATRIX D_8012CC88_identityMatrix;

void Boxing_ResetBoxerState_80104DC8(Obj *o) {
    s16 i;

    o->unkA = o->unkC = 0;
    o->unkE = o->unk10 = 0;
    o->unk14 = o->unk18 = 0;
    o->unk1C = o->unk20 = 0;
    o->unk24 = o->unk28 = 0;
    o->unk2C = o->unk30 = 0;
    o->unk34 = o->unk36 = o->unk38 = 0;
    o->unk3A = o->unk3C = o->unk3E = 0;
    o->unk40 = o->unk42 = 0;
    o->unk44 = o->unk46 = 0;
    o->unk29C = D_8012CC88_identityMatrix;
    o->unk2BC = D_8012CC88_identityMatrix;

    for (i = 0; i < 2; i++) {
        o->unk2DC[i].vx = o->unk2DC[i].vy = o->unk2DC[i].vz = 0;
        o->unk2EC[i] = o->unk2DC[i];
        o->unk2FC[i] = o->unk2DC[i];
    }

    for (i = 0; i < 17; i++) {
        o->unk214[i].vx = 0;
        o->unk214[i].vy = 0;
        o->unk214[i].vz = 0;
    }

    o->unk324 = 0;
    o->unk326 = 0;
    o->unk328 = 0;
    o->unk32A = 0;
    o->unk330 = 0;
    o->unk36E = o->unk370 = 0;

    for (i = 0; i < 2; i++) {
        o->unk372[i] = 0;
        o->unk376[i] = 0;
        o->unk37A[i] = 0;
    }

    for (i = 0; i < 8; i++) {
        o->unk37E[i] = o->unk38E[i] = 0;
    }

    o->unk39E = 0;
    o->unk770 = o->unk772 = o->unk774 = o->unk776 = 0;
}
