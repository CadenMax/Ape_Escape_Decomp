#include "ctx.h"
#include "roommodel.h"

typedef struct SndA {
    s16 unk0[5];
    s16 sizeZ;                          // 0x0A RoomObj.sizeZ
    s16 unkC;
    s16 model;                          // 0x0E RoomObj.model
    s16 unk10[20];
} SndA;

typedef struct SndB {
    s16 unk0[11];
    s16 count;                          // 0x16 SpawnEntry.unk16
} SndB;

typedef struct Ctl {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 timer;                          // hold countdown in state 1
    s16 countEntry;                     // spawn entry whose count drives the z scale (-1 = none)
    s16 scaleMax;                       // largest z scale; reaching it starts the hold
    s16 scaleMin;                       // smallest (rest) z scale
    s16 shrinkStep;                     // subtracted from the scale per frame in state 2
    s16 holdFrames;                     // loaded into timer on reaching scaleMax from state 0; the hold (state 1) lasts holdFrames + 1 frames
    s16 scaleZ;                         // current z scale
    s16 baseSizeZ;                      // the object's sizeZ at scale 1
    s16 loopSE;                         // handle of loop SE 0x7F, -1 = none
} Ctl;

typedef struct SVec3 {
    s16 x;
    s16 y;
    s16 z;
} SVec3;

extern struct Glob {
    u8 pad0[0x8214];
    SndA *roomObjs;                     // Game.roomObjs (0x8214)
    u8 pad1[0x10];
    SndB *gimmickEntries;                 // Game.gimmickEntries (0x8228)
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
    obj = &D_800EC410_game.roomObjs[self->roomObj];
    if (self->countEntry >= 0) {
        e = self->countEntry + D_800EC410_game.gimmickEntries;
        count = e->count;
    }

    switch (self->state) {
    case 0:
        if (count < self->scaleZ) {
            self->state = 2;
        } else {
            self->scaleZ = count;
            if (count >= self->scaleMax) {
                self->scaleZ = self->scaleMax;
                self->state = 1;
                self->timer = self->holdFrames;
            }
        }
        break;
    case 1:
        self->timer -= 1;
        if (self->timer < 0) {
            self->state = 2;
        }
        break;
    case 2:
        self->scaleZ -= self->shrinkStep;
        if (self->scaleZ < count) {
            self->scaleZ = count;
            if (count >= self->scaleMax) {
                self->scaleZ = self->scaleMax;
                self->state = 1;
                self->timer = self->scaleMin; // scaleMin, not holdFrames (true to the bytes)
            } else {
                self->state = 0;
            }
        } else if (self->scaleZ < self->scaleMin) {
            self->scaleZ = self->scaleMin;
            self->state = 0;
        }
        break;
    }

    if (self->scaleZ > self->scaleMin) {
        if (self->loopSE < 0) {
            self->loopSE = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, self->loopSE, 0x1800, obj);
        }
    } else if (self->loopSE >= 0) {
        Sound_StopSE_80088144(0x7F, self->loopSE);
        self->loopSE = -1;
    }

    if (obj->model > 0) {
        scale.x = scale.y = 0x1000;
        scale.z = self->scaleZ;
        Matrix_FromScale_800147F0(&scale, D_800B4E24_roomModels[obj->model].rotOrMtx);
        prod = self->baseSizeZ * self->scaleZ;
        if (prod < 0) {
            prod += 0xFFF;
        }
        obj->sizeZ = prod >> 12;
    }
    return 0;
}
