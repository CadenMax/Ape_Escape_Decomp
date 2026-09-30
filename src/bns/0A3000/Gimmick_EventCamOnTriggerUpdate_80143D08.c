#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Actor;

extern Game D_800EC410_game;
extern void EventCam_Start_8004D3BC(s32, Actor *);

s32 Gimmick_EventCamOnTriggerUpdate_80143D08(Actor *arg0) {
    SpawnEntry *e;

    if (arg0->unk2 == 0) {
        e = D_800EC410_game.spawnEntries;
        e += arg0->unk8;
        if (e->state == 1) {
            arg0->unk2 = 1;
            EventCam_Start_8004D3BC(0, arg0);
            D_800EC410_game.freezeFlags = 7;
        }
    }
    return 0;
}
