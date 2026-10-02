#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ent {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state: 0 hidden, waiting for watchEntry; 1 growing; 2 done
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 timer;                          // frames grown so far (z scale = timer / duration)
    s16 watchEntry;                     // spawn entry whose state 1 starts the grow-in
    s16 duration;                       // grow length in frames
} Ent;

typedef struct Scale {
    s16 x;
    s16 y;
    s16 z;
} Scale;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Sound_PlaySE_800878D0(s32);
extern void EventCam_Start_8004D3BC(s32);
extern void Matrix_FromScale_800147F0(Scale *, s32);

s32 Gimmick_GrowInUpdate_801444E4(Ent *self) {
    Scale scale;
    RoomObj *obj;
    SpawnEntry *trigger;
    s16 timer;
    s32 duration;
    s32 model;
    s32 state;

    obj = &D_800EC410_game.roomObjs[self->roomObj];
    state = self->state;
    if (state != 1) {
        if (state < 2) {
            if (state == 0) {
                trigger = &D_800EC410_game.gimmickEntries[self->watchEntry];
                if (trigger->state == 1) {
                    self->state = 1;
                    self->timer = 0;
                    model = obj->model;
                    if (model >= 0) {
                        D_800B4E24_roomModels[model].areaMask = 0xFFFFU;
                    }
                    obj->flags = obj->flags & 0x7FFF;
                    Sound_PlaySE_800878D0(0x9C);
                    EventCam_Start_8004D3BC(1);
                    D_800EC410_game.freezeFlags = 7;
                }
            }
        }
    } else {
        duration = self->duration;
        timer = self->timer + 1;
        self->timer = timer;
        if (duration < timer) {
            self->state = 2;
            Sound_PlaySE_800878D0(0x9C);
            obj->sizeZ = obj->unk36;
        } else {
            obj->sizeZ = obj->unk36 * timer / duration;
        }
        scale.y = 0x1000;
        scale.x = 0x1000;
        scale.z = (self->timer << 12) / self->duration;
        model = obj->model;
        if (model >= 0) {
            Matrix_FromScale_800147F0(&scale, D_800B4E24_roomModels[model].rotOrMtx);
        }
    }
    return 0;
}
