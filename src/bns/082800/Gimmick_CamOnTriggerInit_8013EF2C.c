#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Obj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Obj;

extern Game D_800EC410_game;

s32 Gimmick_CamOnTriggerInit_8013EF2C(Obj *arg0) {
    SpawnEntry *e;
    s32 temp;

    e = D_800EC410_game.spawnEntries + arg0->unk8;
    temp = e->state;
    if (temp == 1) {
        arg0->unk2 = temp;
    } else {
        arg0->unk2 = 0;
    }
    return 0;
}
