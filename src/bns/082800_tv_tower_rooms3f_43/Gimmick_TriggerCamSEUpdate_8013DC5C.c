#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 timer;                          // frames since the camera started; the SE stops at 0x3D
    s16 watchEntry;                     // spawn entry whose state 1 starts the camera (< 0 = disabled)
    s16 unkA;
    s16 eventCam;                       // event camera number + 1
    s16 unkE;
    s16 unk10;
    s16 loopSE;                         // loop SE 0xB9 handle
} Actor;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;

extern s16 Sound_PlayLooped_800879B8(s32 arg0, s32 arg1);
extern void EventCam_Start_8004D3BC(s32 arg0);
extern void Sound_StopSE_80088144(s32 arg0, s32 arg1);

s32 Gimmick_TriggerCamSEUpdate_8013DC5C(Actor *g) {
    s16 slot;
    s32 state;
    SpawnEntry *e;

    slot = g->watchEntry;
    if (slot < 0) {
        return 0;
    }
    switch (g->state) {
    case 0:
        e = D_800EC410_game.gimmickEntries;
        e += slot;
        state = e->state;
        if (state == 1) {
            g->loopSE = Sound_PlayLooped_800879B8(0, 0xB9);
            EventCam_Start_8004D3BC(g->eventCam - 1);
            D_800EC410_game.freezeFlags = 7;
            D_800EC2F8_playerFloorObj = -1;
            g->state = state;
            g->timer = 0;
        }
        break;
    case 1:
        g->timer += 1;
        if (g->timer >= 0x3D) {
            Sound_StopSE_80088144(0xB9, g->loopSE);
            g->state = 2;
        }
        break;
    case 2:
        break;
    }
    return 0;
}
