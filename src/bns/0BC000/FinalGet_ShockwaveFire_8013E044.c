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

void FinalGet_ShockwaveFire_8013E044(UnkVec *arg0) {
    UnkEntry *p;
    s32 i;
    s32 flag;
    s32 offXZ;
    s32 offY;

    i = 0;
    flag = 1;
    offXZ = -0x100;
    offY = -0xA00;
    p = D_801427A0_shockwave;
    for (; i >= 0; i--, p++) {
        if (p->unk0A == 0) {
            p->unk0A = flag;
            p->unk0B = 0;
            p->unk1A = 0;
            p->unk04 = arg0->x;
            p->unk06 = arg0->y;
            p->unk08 = arg0->z;
            p->unk0C = *arg0;
            p->unk14 = offXZ - arg0->x;
            p->unk16 = offY - arg0->y;
            p->unk18 = offXZ - arg0->z;
            func_80030200(&p->unk14, &p->unk14);
            return;
        }
    }
}
