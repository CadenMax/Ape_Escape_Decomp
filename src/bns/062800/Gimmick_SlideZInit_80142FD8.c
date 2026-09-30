#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct UnkArg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u16 unkC;
} UnkArg;

extern Game D_800EC410_game;

s32 Gimmick_SlideZInit_80142FD8(UnkArg *arg0) {
    RoomObj *temp;
    SpawnEntry *temp2;

    temp = D_800EC410_game.roomObjs + arg0->unk4;
    temp2 = D_800EC410_game.spawnEntries + arg0->unk8;
    if (temp2->state == 1) {
        arg0->unk2 = 2;
        temp->z = temp->z + arg0->unkC;
    } else {
        arg0->unk2 = 0;
        arg0->unk6 = 0;
        temp->baseZ = temp->z;
    }
    return 0;
}
