#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    char unk0[2];
    s16 state;                          // 0x02 SpawnEntry.state
    char unk4[4];
    s16 watchEntry;                     // spawn entry whose state 1 starts the camera
    char unkA[2];
    s16 eventCam;                       // event camera number + 1
} Arg;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;
extern void EventCam_Start_8004D3BC(s32);

s32 CamOnTrigger_Update_800931F0(Arg *e) {
    s16 idx;
    s32 state;
    SpawnEntry *target;

    idx = e->watchEntry;
    if (idx < 0) {
        return 0;
    }
    if (e->state != 0) {
        return 0;
    }
    target = &D_800EC410_game.gimmickEntries[idx];
    state = target->state;
    if (state == 1) {
        EventCam_Start_8004D3BC(e->eventCam - 1);
        D_800EC410_game.freezeFlags = 7;
        D_800EC2F8_playerFloorObj = -1;
        e->state = state;
    }
    return 0;
}
