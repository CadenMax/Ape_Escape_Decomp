#include "ctx.h"
#include "roommodel.h"

typedef struct SndA {
    s16 unk0[5];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10[20];
} SndA;

typedef struct SndB {
    s16 unk0[11];
    s16 unk16;
} SndB;

typedef struct Ctl {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Ctl;

typedef struct SVec3 {
    s16 x;
    s16 y;
    s16 z;
} SVec3;

extern struct Glob {
    u8 pad0[0x8214];
    SndA *unk8214;
    u8 pad1[0x10];
    SndB *unk8228;
} D_800EC410_game;

extern RoomModel *D_800B4E24_roomModels;

extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, SndA *);
extern void Sound_StopSE_80088144(s32, s32);
extern void Matrix_FromScale_800147F0(SVec3 *, s32);

s32 Gimmick_CountStretchUpdate_8014153C(Ctl *arg0) {
    SVec3 sp10;
    SndA *temp_s1;
    SndB *temp_b;
    s32 var_a1;
    s32 prod;

    var_a1 = 0;
    temp_s1 = &D_800EC410_game.unk8214[arg0->unk4];
    if (arg0->unk8 >= 0) {
        temp_b = arg0->unk8 + D_800EC410_game.unk8228;
        var_a1 = temp_b->unk16;
    }

    switch (arg0->unk2) {
    case 0:
        if (var_a1 < arg0->unk12) {
            arg0->unk2 = 2;
        } else {
            arg0->unk12 = var_a1;
            if (var_a1 >= arg0->unkA) {
                arg0->unk12 = arg0->unkA;
                arg0->unk2 = 1;
                arg0->unk6 = arg0->unk10;
            }
        }
        break;
    case 1:
        arg0->unk6 -= 1;
        if (arg0->unk6 < 0) {
            arg0->unk2 = 2;
        }
        break;
    case 2:
        arg0->unk12 -= arg0->unkE;
        if (arg0->unk12 < var_a1) {
            arg0->unk12 = var_a1;
            if (var_a1 >= arg0->unkA) {
                arg0->unk12 = arg0->unkA;
                arg0->unk2 = 1;
                arg0->unk6 = arg0->unkC;
            } else {
                arg0->unk2 = 0;
            }
        } else if (arg0->unk12 < arg0->unkC) {
            arg0->unk12 = arg0->unkC;
            arg0->unk2 = 0;
        }
        break;
    }

    if (arg0->unk12 > arg0->unkC) {
        if (arg0->unk16 < 0) {
            arg0->unk16 = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, arg0->unk16, 0x1800, temp_s1);
        }
    } else if (arg0->unk16 >= 0) {
        Sound_StopSE_80088144(0x7F, arg0->unk16);
        arg0->unk16 = -1;
    }

    if (temp_s1->unkE > 0) {
        sp10.x = sp10.y = 0x1000;
        sp10.z = arg0->unk12;
        Matrix_FromScale_800147F0(&sp10, D_800B4E24_roomModels[temp_s1->unkE].mtx);
        prod = arg0->unk14 * arg0->unk12;
        if (prod < 0) {
            prod += 0xFFF;
        }
        temp_s1->unkA = prod >> 12;
    }
    return 0;
}
