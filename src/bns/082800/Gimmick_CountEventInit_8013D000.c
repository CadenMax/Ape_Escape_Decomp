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

s32 Gimmick_CountEventInit_8013D000(Unk8013D000 *arg0) {
    SpawnEntry *ptr = &D_800EC410_game.spawnEntries[arg0->unk8];

    if (ptr->count > arg0->unkA) {
        Gimmick_Trigger_8008FD10(arg0->unkE, arg0);
        Gimmick_Trigger_8008FD10(arg0->unk10, arg0);
        arg0->unk2 = 2;
    } else {
        arg0->unk2 = 0;
    }
    return 0;
}
