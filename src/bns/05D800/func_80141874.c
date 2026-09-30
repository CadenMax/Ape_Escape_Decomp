#include "ctx.h"
#include "game.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
} Arg;

typedef struct RoomObj {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ s16 unk6[9];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ s16 unk1A[12];
    /* 0x32 */ s16 unk32;
    /* 0x34 */ s16 unk34[2];
} Ent;

extern Game D_800EC410;
extern s16 D_800EC2F8;

extern void Sound_PlaySEAt_80087AF8(s32, Ent *);

s32 func_80141874(Arg *arg0) {
    Ent *ent;
    s16 idx;

    idx = arg0->unk4;
    ent = &D_800EC410.roomObjs[idx];

    switch (arg0->unk2) {
    case 0:
        if ((D_800EC2F8 == idx) && (arg0->unk6 == 0)) {
            ent->unk18 = (ent->unk18 & 0xFFF0) | 2;
            arg0->unk6 = 1;
            arg0->unk2 = 1;
            arg0->unk12 = ent->unk0;
            arg0->unk14 = ent->unk2;
            arg0->unk16 = ent->unk4;
            Sound_PlaySEAt_80087AF8(0x9C, ent);
            break;
        }
        goto block_17;
    case 1:
        if (ent->unk32 == 0xB5) {
            Sound_PlaySEAt_80087AF8(0x9C, ent);
        }
        if (ent->unk32 >= ((arg0->unkC * 2) + 1)) {
            ent->unk18 = (ent->unk18 & 0xFFF0) | 1;
            arg0->unk2 = 2;
            goto block_24;
        }
        break;
    case 2:
        if ((D_800EC2F8 == idx) && (arg0->unk6 == 0)) {
            ent->unk18 = (ent->unk18 & 0xFFF0) | 2;
            arg0->unk2 = 3;
            arg0->unk6 = 1;
            arg0->unk12 = ent->unk0;
            arg0->unk14 = ent->unk2;
            arg0->unk16 = ent->unk4;
            break;
        }
block_17:
        if ((D_800EC2F8 < 0) && (arg0->unk6 != 0)) {
            arg0->unk6 = 0;
        }
        break;
    case 3:
        if (ent->unk32 == 0xDD) {
            Sound_PlaySEAt_80087AF8(0x9C, ent);
        }
        if (ent->unk32 == 1) {
            ent->unk18 = (ent->unk18 & 0xFFF0) | 1;
            arg0->unk2 = 0;
            Sound_PlaySEAt_80087AF8(0x9C, ent);
block_24:
            arg0->unk6 = (D_800EC2F8 == arg0->unk4);
        }
        break;
    }
    return 0;
}
