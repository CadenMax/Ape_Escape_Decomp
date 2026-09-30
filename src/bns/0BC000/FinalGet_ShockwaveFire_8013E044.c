#include "ctx.h"

typedef struct UnkVec {
    u16 x;
    u16 y;
    u16 z;
    u16 w;
} UnkVec;

typedef struct UnkEntry {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ u16 unk04;
    /* 0x06 */ u16 unk06;
    /* 0x08 */ u16 unk08;
    /* 0x0A */ u8 unk0A;
    /* 0x0B */ u8 unk0B;
    /* 0x0C */ UnkVec unk0C;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ u8 unk1A;
    /* 0x1B */ u8 unk1B;
} UnkEntry;

extern UnkEntry D_801427A0_shockwave[];
extern void func_80030200(s16 *a, s16 *b);

void FinalGet_ShockwaveFire_8013E044(UnkVec *pos) {
    UnkEntry *wave;
    s32 i;
    s32 flag;
    s32 offXZ;
    s32 offY;

    i = 0;
    flag = 1;
    offXZ = -0x100;
    offY = -0xA00;
    wave = D_801427A0_shockwave;
    for (; i >= 0; i--, wave++) {
        if (wave->unk0A == 0) {
            wave->unk0A = flag;
            wave->unk0B = 0;
            wave->unk1A = 0;
            wave->unk04 = pos->x;
            wave->unk06 = pos->y;
            wave->unk08 = pos->z;
            wave->unk0C = *pos;
            wave->unk14 = offXZ - pos->x;
            wave->unk16 = offY - pos->y;
            wave->unk18 = offXZ - pos->z;
            func_80030200(&wave->unk14, &wave->unk14);
            return;
        }
    }
}
