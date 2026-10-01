#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ent {
    s16 unk0;
    s16 unk2;
    u8 pad4[4];
    s16 unk8;
    s16 unkA;
} Ent;

extern Game D_800EC410_game;
extern void EventCam_Start_8004D3BC(s32, Ent *);

s32 Gimmick_CamOnTriggerUpdate_8013D9A4(Ent *e) {
    s16 trigIdx;
    s32 state;
    s32 offset;
    SpawnEntry *trigger;

    trigIdx = e->unk8;
    if (trigIdx < 0) {
        return 0;
    }
    if (e->unk2 != 0) {
        return 0;
    }
    trigger = D_800EC410_game.spawnEntries;
    offset = trigIdx * 24;
    trigger = (SpawnEntry *)((u8 *)trigger + offset);
    state = trigger->state;
    if (state == 1) {
        e->unk2 = state;
        EventCam_Start_8004D3BC(e->unkA - 1, e);
        D_800EC410_game.freezeFlags = 3;
    }
    return 0;
}
