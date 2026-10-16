#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    char pad0[0x2];
    s16 state;                          // 0 until the watched entry reaches state 1, then 2 (the SpawnEntry.state slot of the twin Gimmick_BreakOnTriggerUpdate)
    s16 roomObj;                        // index into D_800EC410_game.roomObjs (SpawnEntry.roomObj slot)
    char pad6[0x6];
    s16 watchEntry;                     // spawn entry whose state 1 breaks this object
} Actor;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Pad_Vibrate_8001418C(s32, s32, s32, Actor *);
extern void Effect_Break_8006AAC0(RoomObj *, s16, s32);
extern void Camera_Shake_80048A20(s32);

// Not in any handler table or call: when the spawn entry in its +0xC field (watchEntry) reaches state 1 it sets its object's flags 0x8000, sets its own state to 2 and calls Pad_Vibrate, and if the object has a model hides it, spawns Effect_Break_8006AAC0(variant 1) debris and calls Camera_Shake(0). Gimmick_BreakOnTriggerUpdate_801412C4 is the same break except that it reads the watched entry from +8, sets state 1 and shakes the camera even without a model.
s32 Gimmick_BreakOnTriggerAltUpdate_8013FDC8(Actor *a) {
    RoomObj *obj;
    SpawnEntry *entry;
    s16 model;

    if (a->state == 0) {
        entry = D_800EC410_game.gimmickEntries + a->watchEntry;
        if (entry->state == 1) {
            obj = &D_800EC410_game.roomObjs[a->roomObj];
            obj->flags |= 0x8000;
            a->state = 2;
            Pad_Vibrate_8001418C(0, 1, 3, a);
            model = obj->model;
            if (model >= 0) {
                D_800B4E24_roomModels[model].areaMask = 0;
                Effect_Break_8006AAC0(obj, obj->model, 1);
                Camera_Shake_80048A20(0);
            }
        }
    }
    return 0;
}
