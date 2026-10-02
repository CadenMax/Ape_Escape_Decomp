#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctl {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj (index into D_800EC410_game.roomObjs)
    s16 holdTimer;                      // frames left at full size (state 1); state 2 when < 0
    s16 watchEntry;                     // spawn entry whose count drives the growth (< 0 = none, count 0)
    s16 threshold;                      // count at which the scale stops (clamped to it) and holds; Init writes it into the watched entry's unk6
    s16 holdFrames;                     // frames the full size is held
    s16 decayStep;                      // amount scale drops per frame in state 2
    s16 axis;                           // 0 = x, 1 = z, else y (GreatWall_CountGrowApply)
    s16 scale;                          // current scale (follows the count, clamped to threshold), x/0x1000 in GreatWall_CountGrowApply
    s16 loopSE;                         // Sound_PlayLooped handle for SE 0x7F, -1 = none
} Ctl;

extern Game D_800EC410_game;

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern s32 Sound_SetSEPosVolume_80087C0C(s32, s32, s32, RoomObj *);
extern s32 Sound_StopSE_80088144(s32, s32);
extern s32 GreatWall_CountGrowApply_801404B0(RoomObj *, Ctl *);

s32 Gimmick_CountGrowUpdate_801402C0(Ctl *self) {
    RoomObj *obj;
    SpawnEntry *counter;
    s32 count;
    u16 prev;

    count = 0;
    obj = &D_800EC410_game.roomObjs[self->roomObj];
    if (self->watchEntry >= 0) {
        counter = &D_800EC410_game.gimmickEntries[self->watchEntry];
        count = counter->count;
    }

    switch (self->state) {
    case 0:
        prev = self->scale;
        if (count < self->scale) {
            self->state = 2;
            self->scale = prev - self->decayStep;
        } else {
            self->scale = count;
            if (count >= self->threshold) {
                self->scale = self->threshold;
                self->state = 1;
                self->holdTimer = self->holdFrames;
            }
        }
        break;
    case 1:
        self->holdTimer = self->holdTimer - 1;
        if (self->holdTimer < 0) {
            self->state = 2;
        }
        break;
    case 2:
        self->scale = self->scale - self->decayStep;
        if (self->scale < count) {
            self->scale = count;
            if (count >= self->threshold) {
                self->scale = self->threshold;
                self->state = 1;
                self->holdTimer = self->holdFrames;
            } else {
                self->state = 0;
            }
        } else if (self->scale < 0) {
            self->scale = 0;
            self->state = 0;
        }
        break;
    }

    if (self->scale != 0) {
        if (self->loopSE < 0) {
            self->loopSE = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, self->loopSE, 0x1000, obj);
        }
    } else {
        if (self->loopSE >= 0) {
            Sound_StopSE_80088144(0x7F, self->loopSE);
            self->loopSE = -1;
        }
    }
    GreatWall_CountGrowApply_801404B0(obj, self);
    return 0;
}
