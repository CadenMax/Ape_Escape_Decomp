#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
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
} Ctrl;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_AppearOnTriggerInit_80141A6C(Ctrl *arg0) {
    s32 temp_a0;
    s32 temp_a2;
    s32 temp_v1;
    RoomObj *temp_a1;
    SpawnEntry *thing;

    temp_a1 = D_800EC410_game.roomObjs + arg0->unk4;
    temp_a0 = temp_a1->model;
    temp_a1->flags = (temp_a1->flags & 0xFFF0) | 1;
    if (temp_a0 >= 0) {
        D_800B4E24_roomModels[temp_a0].areaMask = 0;
    }
    temp_v1 = arg0->unkA;
    arg0->unk6 = 0;
    if (temp_v1 >= 0) {
        thing = D_800EC410_game.spawnEntries + temp_v1;
        temp_a2 = thing->state;
        if (temp_a2 == 1) {
            temp_a0 = temp_a1->model;
            if (temp_a0 >= 0) {
                D_800B4E24_roomModels[temp_a0].areaMask = 0xFFFF;
            }
            temp_a1->flags = (temp_a1->flags & 0xFFF0) | 2;
            arg0->unk2 = temp_a2;
            return 0;
        }
    }
    arg0->unk2 = 0;
    arg0->unk16 = -1;
    return 0;
}
