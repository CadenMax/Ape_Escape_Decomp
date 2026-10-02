#include "ctx.h"
#include "game.h"
#include "roomobj.h"
#include "monkey.h"

extern Game D_800EC410_game;
extern Monkey D_800E55C0_monkeys[8];
extern u16 D_800AE9D0_rand1;

// Clears all eight monkeys, then places monkeys 0-2 (state 4, active) on one of two spawn entries each, picked by
// one random bit apiece: unkC or unk12, unkE or unk14, unk10 or count. The chosen entry gets unk8 = monkey + 1
// (Gimmick_RandomMonkeysUpdate_8013D7E8 reads it back).
s32 Gimmick_RandomMonkeysInit_8013D5C0(SpawnEntry *spawn) {
    s32 i;
    s32 r;
    SpawnEntry *e;
    RoomObj *obj;
    s32 idx;

    for (i = 7; i >= 0; i--) {
        D_800E55C0_monkeys[i].state = 0;
    }
    r = ((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 7;

    if (!(r & 1)) {
        e = &D_800EC410_game.gimmickEntries[spawn->unkC];
    } else {
        e = &D_800EC410_game.gimmickEntries[spawn->unk12];
    }
    idx = e->roomObj;
    e->unk8 = 1;
    D_800E55C0_monkeys[0].state = 4;
    obj = &D_800EC410_game.roomObjs[idx];
    D_800E55C0_monkeys[0].posX = obj->x;
    D_800E55C0_monkeys[0].posY = obj->y;
    D_800E55C0_monkeys[0].posZ = obj->z;

    if (!(r & 2)) {
        e = &D_800EC410_game.gimmickEntries[spawn->unkE];
    } else {
        e = &D_800EC410_game.gimmickEntries[spawn->unk14];
    }
    idx = e->roomObj;
    e->unk8 = 2;
    D_800E55C0_monkeys[1].state = 4;
    obj = &D_800EC410_game.roomObjs[idx];
    D_800E55C0_monkeys[1].posX = obj->x;
    D_800E55C0_monkeys[1].posY = obj->y;
    D_800E55C0_monkeys[1].posZ = obj->z;

    if (!(r & 4)) {
        e = &D_800EC410_game.gimmickEntries[spawn->unk10];
    } else {
        e = &D_800EC410_game.gimmickEntries[spawn->count];
    }
    idx = e->roomObj;
    e->unk8 = 3;
    D_800E55C0_monkeys[2].state = 4;
    obj = &D_800EC410_game.roomObjs[idx];
    D_800E55C0_monkeys[2].posX = obj->x;
    D_800E55C0_monkeys[2].posY = obj->y;
    D_800E55C0_monkeys[2].posZ = obj->z;
    return 0;
}
