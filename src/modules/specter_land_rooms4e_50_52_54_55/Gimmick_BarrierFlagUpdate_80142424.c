#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state
    s16 unk4;
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 sets D_800AFB02_barrierFlag
} Arg0;

extern Game D_800EC410_game;
extern s16 D_800AFB02_barrierFlag;

s32 Gimmick_BarrierFlagUpdate_80142424(Arg0 *self) {
    Arg0 *p = self;
    SpawnEntry *e;
    s32 st;

    if (p->state == 0) {
        e = D_800EC410_game.gimmickEntries + p->watchEntry;
        st = e->state;
        if (st == 1) {
            p->state = st;
            D_800AFB02_barrierFlag = st;
        }
    }
    return 0;
}
