#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Arg0;

extern Game D_800EC410_game;

s32 Gimmick_RunOnTriggerInit_80141FCC(Arg0 *arg0) {
    RoomObj *a;
    SpawnEntry *b;
    s32 temp;

    a = D_800EC410_game.roomObjs + arg0->unk4;
    b = D_800EC410_game.spawnEntries + arg0->unk8;
    temp = b->state;
    if (temp == 1) {
        arg0->unk2 = temp;
        a->flags = (a->flags & 0xFFF0) | 2;
    } else {
        arg0->unk2 = 0;
        a->flags = (a->flags & 0xFFF0) | 1;
    }
    arg0->unk6 = 0;
    return 0;
}
