#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern void TrickCastle_CountGrowApply_80143E94(RoomObj *, SpawnEntry *);

s32 Gimmick_CountGrowInit_80143BF8(SpawnEntry *arg0) {
    RoomObj *temp_a2;
    SpawnEntry *temp_b;
    s16 temp_v1;

    temp_a2 = &D_800EC410_game.roomObjs[arg0->roomObj];
    temp_a2->flags = (temp_a2->flags & 0xFFF0) | 1;
    arg0->state = 0;
    arg0->unk12 = 0;
    arg0->unk14 = -1;
    arg0->unk6 = arg0->unk10;
    temp_a2->unk32 = temp_a2->sizeX;
    temp_a2->unk34 = temp_a2->sizeY;
    temp_a2->unk36 = temp_a2->sizeZ;
    temp_v1 = arg0->unkA;
    if (temp_v1 >= 0) {
        temp_b = D_800EC410_game.spawnEntries + temp_v1;
        temp_b->unk6 = 0x1000;
    }
    if (temp_a2->model >= 0) {
        TrickCastle_CountGrowApply_80143E94(temp_a2, arg0);
    }
    return 0;
}
