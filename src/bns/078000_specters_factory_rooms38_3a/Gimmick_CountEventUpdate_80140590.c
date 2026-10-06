#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state: 0 waiting, 1 count reached, 2 fired
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose count is compared with threshold
    s16 threshold;                      // the count must exceed this
    s16 eventCam;                       // event camera number + 1 (0 = none)
    s16 target1;                        // first spawn entry triggered
    s16 target2;                        // second spawn entry triggered
} Actor;

extern Game D_800EC410_game;
extern void Gimmick_Trigger_8008FD10(s32, Actor *);
extern void EventCam_Start_8004D3BC(s32);

// Like CamOnCount_Update_8009309C, but also triggers entries unkE and unk10, and skips the camera in gameMode 0x13.
s32 Gimmick_CountEventUpdate_80140590(Actor *e)
{
    SpawnEntry *counter;
    s16 cam;

    switch (e->state) {
    case 0:
        counter = &D_800EC410_game.gimmickEntries[e->watchEntry];
        if (counter->unk16 > e->threshold) {
            if (D_800EC410_game.playerMode == 8) {
                e->state = 1;
            }
        }
        break;
    case 1:
        if (D_800EC410_game.playerMode == 0) {
            Gimmick_Trigger_8008FD10(e->target1, e);
            Gimmick_Trigger_8008FD10(e->target2, e);
            e->state = 2;
            if (D_800EC410_game.gameMode != 0x13) {
                cam = e->eventCam;
                if (cam > 0) {
                    EventCam_Start_8004D3BC(cam - 1);
                }
                D_800EC410_game.freezeFlags = 7;
            }
        }
        break;
    case 2:
        break;
    }
    return 0;
}
