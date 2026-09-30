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

s32 Gimmick_EventCamOnTriggerInit_80143CB8(Obj *arg0) {
    SpawnEntry *p;
    s32 temp;

    p = D_800EC410_game.spawnEntries + arg0->unk8;
    temp = p->state;
    if (temp == 1) {
        arg0->unk2 = temp;
    } else {
        arg0->unk2 = 0;
    }
    return 0;
}
