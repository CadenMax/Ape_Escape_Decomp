#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct UnkArg {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose count is compared with threshold
    s16 threshold;                      // the count must exceed this
    s16 eventCam;                       // event camera number + 1 (0 = none); started by the Update
    s16 target1;                        // first spawn entry triggered
    s16 target2;                        // second spawn entry triggered
} UnkArg;

extern Game D_800EC410_game;
extern s32 Gimmick_Trigger_8008FD10(s16, UnkArg *);

s32 Gimmick_TriggerOnCountInit_8013EDA0(UnkArg *g) {
    SpawnEntry *e;

    e = D_800EC410_game.gimmickEntries + g->watchEntry;
    if (e->unk16 > g->threshold) {
        Gimmick_Trigger_8008FD10(g->target1, g);
        Gimmick_Trigger_8008FD10(g->target2, g);
        g->state = 2;
    } else {
        g->state = 0;
    }
    return 0;
}
