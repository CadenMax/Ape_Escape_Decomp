#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose nonzero state starts the ease
    s16 easeTarget;                     // value both room objects' unk2A are eased to over 30 frames: their spin period (roomobj.h unk2A for spin shapes; seen in the running game, the spin phase wraps at the new value after the ease)
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 loopSE;                         // loop SE 0xB4 handle
    s16 easeStart0;                     // roomObjs[roomObj].unk2A at room start, the start of the ease
    s16 easeStart1;                     // roomObjs[roomObj + 1].unk2A at room start, the start of the ease
} Actor;

extern Game D_800EC410_game;
extern s16 Sound_PlayLooped_800879B8(s32, s32);

s32 Gimmick_SpinEaseInit_8013E2A8(Actor *g) {
    SpawnEntry *e = &D_800EC410_game.gimmickEntries[g->watchEntry];
    RoomObj *obj;

    if (e->state != 0) {
        g->state = 2;
        obj = &D_800EC410_game.roomObjs[g->roomObj];
        obj->unk2A = g->easeTarget;
        obj = &D_800EC410_game.roomObjs[g->roomObj + 1];
        obj->unk2A = g->easeTarget;
    } else {
        g->state = 0;
        obj = &D_800EC410_game.roomObjs[g->roomObj];
        g->easeStart0 = obj->unk2A;
        g->easeStart1 = D_800EC410_game.roomObjs[g->roomObj + 1].unk2A;
        g->loopSE = Sound_PlayLooped_800879B8(0, 0xB4);
    }
    g->unk6 = 0;
    return 0;
}
