#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    char pad0[0x2];
    s16 unk2;
    s16 unk4;
    char pad6[0x6];
    s16 unkC;
} Actor;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Pad_Vibrate_8001418C(s32, s32, s32, Actor *);
extern void Effect_Break_8006AAC0(RoomObj *, s16, s32);
extern void Camera_Shake_80048A20(s32);

// Not in any handler table or call: when spawn entry unkC reaches state 1 it hides its object's model, sets flags 0x8000, Pad_Vibrate, Effect_Break_8006AAC0(variant 1) debris and Camera_Shake(0) -- the same break as Gimmick_BreakOnTriggerUpdate_801412C4.
s32 Gimmick_BreakOnTriggerAltUpdate_8013FDC8(Actor *a) {
    RoomObj *obj;
    SpawnEntry *entry;
    s16 model;

    if (a->unk2 == 0) {
        entry = D_800EC410_game.spawnEntries + a->unkC;
        if (entry->state == 1) {
            obj = &D_800EC410_game.roomObjs[a->unk4];
            obj->flags |= 0x8000;
            a->unk2 = 2;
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
