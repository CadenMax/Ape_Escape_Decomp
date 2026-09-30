#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
} Entity;

extern Game D_800EC410_game;

extern void Gimmick_Trigger_8008FD10(s32 arg0, Entity *arg1);

s32 Gimmick_TriggerOnCountInit_801426B4(Entity *arg0) {
    SpawnEntry *p;

    p = &D_800EC410_game.spawnEntries[arg0->unk08];
    if (p->count > arg0->unk0A) {
        Gimmick_Trigger_8008FD10(arg0->unk0E, arg0);
        Gimmick_Trigger_8008FD10(arg0->unk10, arg0);
        arg0->unk02 = 2;
    } else {
        arg0->unk02 = 0;
    }
    return 0;
}
