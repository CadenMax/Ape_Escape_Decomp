#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct EntA {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} EntA;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_RiseAndHideInit_8013D19C(EntA *arg0) {
    s16 temp;
    SpawnEntry *ptr;

    arg0->unk6 = 0;
    ptr = &D_800EC410_game.spawnEntries[arg0->unk8];
    if (ptr->state == 0) {
        arg0->unk2 = 0;
    } else {
        arg0->unk2 = 2;
        temp = arg0->unkC;
        if (temp >= 0) {
            D_800B4E24_roomModels[temp].areaMask = 0;
        }
    }
    return 0;
}
