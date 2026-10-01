#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Unk8013D000 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Unk8013D000;

extern Game D_800EC410_game;

extern s32 Gimmick_Trigger_8008FD10(s16, Unk8013D000 *);

s32 Gimmick_CountEventInit_8013D000(Unk8013D000 *g) {
    SpawnEntry *e = &D_800EC410_game.spawnEntries[g->unk8];

    if (e->count > g->unkA) {
        Gimmick_Trigger_8008FD10(g->unkE, g);
        Gimmick_Trigger_8008FD10(g->unk10, g);
        g->unk2 = 2;
    } else {
        g->unk2 = 0;
    }
    return 0;
}
