#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct SoundObj {
    s16 unk0;
    s16 state;
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 scale;                          // current scale, 0x1000 = full size; passed to the apply function
    s16 axis;                           // 0 scales x (sizeX), 1 z (sizeZ), else y (sizeY)
    s16 countEntry;                     // spawn entry whose count drives the scale (< 0 = use the count argument)
    s16 holdFrames;                     // hold length loaded on reaching full scale
    s16 shrinkStep;                     // subtracted from the scale per frame in state 2
    s16 scaleMin;                       // smallest (rest) scale; the loop SE runs while scale != scaleMin
    s16 timer;                          // hold countdown in state 1
    s16 loopSE;                         // handle of loop SE 0x7F, -1 = none
} SoundObj;

extern Game D_800EC410_game;

extern s16 Sound_PlayLooped_800879B8(s32 a, s32 b);
extern void Sound_SetSEPosVolume_80087C0C(s32 a, s32 b, s32 c, RoomObj *d);
extern void Sound_StopSE_80088144(s32 a, s32 b);
extern void TrickCastle_CountGrowApply_80143E94(RoomObj *a, SoundObj *b);

s32 Gimmick_CountGrowUpdate_80143CC0(SoundObj *self, s32 count) {
    s32 cur;
    RoomObj *obj;
    SpawnEntry *ent;

    cur = count;
    obj = &D_800EC410_game.roomObjs[self->roomObj];
    if (self->countEntry >= 0) {
        ent = &D_800EC410_game.gimmickEntries[self->countEntry];
        cur = ent->unk16;
    }

    switch (self->state) {
    case 0:
        if (cur < self->scale) {
            self->state = 2;
        } else {
            self->scale = cur;
            if (cur >= 0x1000) {
                self->scale = 0x1000;
                self->state = 1;
                self->timer = self->holdFrames;
            }
        }
        break;
    case 1:
        if (--self->timer < 0) {
            self->state = 2;
        }
        break;
    case 2:
        self->scale -= self->shrinkStep;
        if (self->scale < cur) {
            self->scale = cur;
            self->state = 0;
        } else if (self->scale < self->scaleMin) {
            self->scale = self->scaleMin;
            self->state = 0;
        }
        break;
    }

    if (self->scale != self->scaleMin) {
        if (self->loopSE < 0) {
            self->loopSE = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, self->loopSE, 0x1800, obj);
        }
    } else if (self->loopSE >= 0) {
        Sound_StopSE_80088144(0x7F, self->loopSE);
        self->loopSE = -1;
    }
    TrickCastle_CountGrowApply_80143E94(obj, self);
    return 0;
}
