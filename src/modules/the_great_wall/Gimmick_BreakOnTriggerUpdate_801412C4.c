#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj (index into D_800EC410_game.roomObjs)
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 breaks this object
} Arg0;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Camera_Shake_80048A20(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Effect_Break_8006AAC0(RoomObj *, s32, s32);

s32 Gimmick_BreakOnTriggerUpdate_801412C4(Arg0 *self) {
    RoomObj *obj;
    SpawnEntry *trigger;
    s32 trigState;

    obj = &D_800EC410_game.roomObjs[self->roomObj];
    if (self->state == 0) {
        trigger = &D_800EC410_game.gimmickEntries[self->watchEntry];
        trigState = trigger->state;
        if (trigState == 1) {
            Camera_Shake_80048A20(0);
            Pad_Vibrate_8001418C(0, 1, 3);
            self->state = trigState;
            obj->flags |= 0x8000;
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
                Effect_Break_8006AAC0(obj, obj->model, 1);
            }
        }
    }
    return 0;
}
