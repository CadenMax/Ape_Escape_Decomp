#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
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
} Arg;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void EventCam_Start_8004D3BC(s32);

s32 Gimmick_LinkRunTrigger_801414A0(Arg *arg0) {
    RoomObj *obj;
    SpawnEntry *node;
    s32 idx;

    if (arg0->unk4 < 0) {
        return 0;
    }

    EventCam_Start_8004D3BC(0);

    D_800EC410_game.freezeFlags = 7;
    obj = &D_800EC410_game.roomObjs[arg0->unk4];
    arg0->unk2 = 1;
    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
    }
    obj->flags = (obj->flags & 0xFFF0) | 2;
    arg0->unkE = obj->x;
    idx = arg0->unkA;
    arg0->unk10 = obj->y;
    arg0->unk12 = obj->z;
    if (idx >= 0) {
        do {
            node = &D_800EC410_game.spawnEntries[idx];
            obj = &D_800EC410_game.roomObjs[node->roomObj];
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }
            idx = node->unkA;
        } while (idx >= 0);
    }
    return 0;
}
