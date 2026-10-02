#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Entry {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state
    s16 unk4[10];
} Entry;

typedef struct Obj {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state: 0 waiting, 1 fired
    s16 unk4;
    s16 unk6;
    s16 target;                         // spawn entry set to state 5 when it fires
    s16 watchEntry;                     // first spawn entry that must be in state 1
    s16 watchEntry2;                    // second spawn entry that must be in state 1
} Obj;

extern Game D_800EC410_game;

s32 Gimmick_AndGateUpdate_8013F5D4(Obj *g) {
    u8 *entries;
    Entry *p;
    s32 t1;
    s32 t2;

    if (g->state == 0) {
        entries = (u8 *)D_800EC410_game.gimmickEntries;
        p = (Entry *)(entries + g->watchEntry * 24);
        t1 = p->state;
        if (t1 == 1) {
            p = (Entry *)(entries + g->watchEntry2 * 24);
            t2 = p->state;
            if (t2 == t1) {
                p = (Entry *)(entries + g->target * 24);
                p->state = 5;
                g->state = t2;
            }
        }
    }
    return 0;
}
