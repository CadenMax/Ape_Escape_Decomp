#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state
    s16 unk4;
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 starts event camera 0
} Actor;

extern Game D_800EC410_game;
extern void EventCam_Start_8004D3BC(s32, Actor *);

s32 Gimmick_EventCamOnTriggerUpdate_80143D08(Actor *self) {
    SpawnEntry *e;

    if (self->state == 0) {
        e = D_800EC410_game.gimmickEntries;
        e += self->watchEntry;
        if (e->state == 1) {
            self->state = 1;
            EventCam_Start_8004D3BC(0, self);
            D_800EC410_game.freezeFlags = 7;
        }
    }
    return 0;
}
