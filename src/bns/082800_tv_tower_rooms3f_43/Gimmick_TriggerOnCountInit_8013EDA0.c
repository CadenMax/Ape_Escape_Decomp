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
    s16 unkC;
    s16 unkE;
    s16 unk10;
} UnkArg;

extern Game D_800EC410_game;
extern s32 Gimmick_Trigger_8008FD10(s16, UnkArg *);

s32 Gimmick_TriggerOnCountInit_8013EDA0(UnkArg *g) {
    SpawnEntry *e;

    e = D_800EC410_game.spawnEntries + g->unk8;
    if (e->count > g->unkA) {
        Gimmick_Trigger_8008FD10(g->unkE, g);
        Gimmick_Trigger_8008FD10(g->unk10, g);
        g->unk2 = 2;
    } else {
        g->unk2 = 0;
    }
    return 0;
}
