#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 state;
    s16 index;
    s16 stepLatch;                      // 1 after the lift started until Spike's floor object goes < 0; blocks restarting while he stays on
    s16 loopSE;                         // handle of loop SE 0xAE while it runs
    s16 unkA;
    s16 stopStep;                       // the lift stops (mode 1, SE 0xAE stopped) when RoomObj.unk32 reaches stopStep * 2 + 1; probably a path-node duration (unk32 is the path step counter only on path kinds)
    s16 startX;                         // object position when it started (written, no reader in this module)
    s16 startY;                         // see startX
    s16 startZ;                         // see startX
} Actor;

extern Game D_800EC410_game;
typedef struct { s16 v; } S16w;
extern S16w D_800EC2F8_playerFloorObj;
extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, void *);

s32 Gimmick_StepLiftUpdate_801446D4(Actor *self) {
    RoomObj *obj;
    s16 state;
    s16 idx;

    idx = self->index;
    state = self->state;
    obj = D_800EC410_game.roomObjs + idx;
    switch (state) {
    case 0:
        if (self->stepLatch == 0 && D_800EC2F8_playerFloorObj.v == idx) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            self->stepLatch = 1;
            self->state = 1;
            self->startX = obj->x;
            self->startY = obj->y;
            self->startZ = obj->z;
            self->loopSE = Sound_PlayLooped_800879B8(1, 0xAE);
        } else if (D_800EC2F8_playerFloorObj.v < 0 && self->stepLatch != 0) {
            self->stepLatch = 0;
        }
        break;
    case 1:
        if (obj->unk32 >= self->stopStep * 2 + 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            self->state = 0;
            self->stepLatch = (D_800EC2F8_playerFloorObj.v == self->index);
            Sound_StopSE_80088144(0xAE, self->loopSE);
        } else {
            Sound_SetSEPosVolume_80087C0C(0xAE, self->loopSE, 0x1000, obj);
        }
        break;
    }
    return 0;
}
