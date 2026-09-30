#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Arg;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_AppearOnSignalUpdate_8013E20C(Arg *arg0) {
    RoomObj *a;
    SpawnEntry *b;
    s32 idx;

    a = D_800EC410_game.roomObjs + arg0->unk4;
    if (arg0->unk2 == 0) {
        b = D_800EC410_game.spawnEntries + arg0->unk8;
        if (b->state != 0) {
            arg0->unk2 = 1;
            idx = a->model;
            a->flags = a->flags & 0x7FFF;
            if (idx >= 0) {
                D_800B4E24_roomModels[idx].areaMask = 0xFFFF;
            }
        }
    }
    return 0;
}
