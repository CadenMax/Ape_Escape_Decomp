#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctl {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 timer;                          // shrink frame counter
    s16 watchEntry;                     // spawn entry whose state 1 starts the shrink (-1 = none)
    s16 unkA;
    s16 shrinkFrames;                   // frames to shrink to nothing
} Ctl;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_PlaySE_800878D0(s32);
extern void EventCam_Start_8004D3BC(s32);
extern void Matrix_FromScale_800147F0(SVECTOR *, void *);

s32 Gimmick_ShrinkAwayUpdate_801421E4(Ctl *self) {
    SVECTOR scale;
    RoomObj *obj;
    SpawnEntry *e;

    obj = &D_800EC410_game.roomObjs[self->roomObj];
    switch (self->state) {
    case 0:
        if (self->watchEntry >= 0) {
            e = &D_800EC410_game.gimmickEntries[self->watchEntry];
            if (e->state == 1) {
                self->state = 1;
                self->timer = 0;
                Sound_PlaySE_800878D0(0xAA);
                EventCam_Start_8004D3BC(0);
                D_800EC410_game.freezeFlags = 7;
            }
        }
        break;
    case 1:
        self->timer++;
        if (self->timer >= self->shrinkFrames) {
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
            }
            obj->flags |= 0x8000;
            self->state = 2;
        } else {
            scale.vz = 0x1000;
            scale.vx = 0x1000;
            scale.vy = ((self->shrinkFrames - self->timer) << 12) / self->shrinkFrames;
            obj->sizeY = (obj->unk34 * (self->shrinkFrames - self->timer)) / self->shrinkFrames;
            if (obj->model >= 0) {
                Matrix_FromScale_800147F0(&scale, (MATRIX *)D_800B4E24_roomModels[obj->model].rotOrMtx);
            }
        }
        break;
    case 2:
        break;
    }
    return 0;
}
