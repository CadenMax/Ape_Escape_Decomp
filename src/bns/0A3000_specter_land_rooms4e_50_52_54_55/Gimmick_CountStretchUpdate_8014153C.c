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

s32 Gimmick_CountStretchUpdate_8014153C(Ctl *self) {
    SVec3 scale;
    SndA *obj;
    SndB *e;
    s32 count;
    s32 prod;

    count = 0;
    obj = &D_800EC410_game.unk8214[self->unk4];
    if (self->unk8 >= 0) {
        e = self->unk8 + D_800EC410_game.unk8228;
        count = e->unk16;
    }

    switch (self->unk2) {
    case 0:
        if (count < self->unk12) {
            self->unk2 = 2;
        } else {
            self->unk12 = count;
            if (count >= self->unkA) {
                self->unk12 = self->unkA;
                self->unk2 = 1;
                self->unk6 = self->unk10;
            }
        }
        break;
    case 1:
        self->unk6 -= 1;
        if (self->unk6 < 0) {
            self->unk2 = 2;
        }
        break;
    case 2:
        self->unk12 -= self->unkE;
        if (self->unk12 < count) {
            self->unk12 = count;
            if (count >= self->unkA) {
                self->unk12 = self->unkA;
                self->unk2 = 1;
                self->unk6 = self->unkC;
            } else {
                self->unk2 = 0;
            }
        } else if (self->unk12 < self->unkC) {
            self->unk12 = self->unkC;
            self->unk2 = 0;
        }
        break;
    }

    if (self->unk12 > self->unkC) {
        if (self->unk16 < 0) {
            self->unk16 = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, self->unk16, 0x1800, obj);
        }
    } else if (self->unk16 >= 0) {
        Sound_StopSE_80088144(0x7F, self->unk16);
        self->unk16 = -1;
    }

    if (obj->unkE > 0) {
        scale.x = scale.y = 0x1000;
        scale.z = self->unk12;
        Matrix_FromScale_800147F0(&scale, D_800B4E24_roomModels[obj->unkE].mtx);
        prod = self->unk14 * self->unk12;
        if (prod < 0) {
            prod += 0xFFF;
        }
        obj->unkA = prod >> 12;
    }
    return 0;
}
