#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state: 0 waiting, 1 count passed while playerMode was 8 (capture), 2 fired (or passed already at Init)
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose count is compared with threshold
    s16 threshold;                      // the count must exceed this
    s16 eventCam;                       // event camera number + 1 (0 = none)
    s16 target1;                        // first spawn entry triggered
    s16 target2;                        // second spawn entry triggered
} Actor;

extern Game D_800EC410_game;
extern void Mechanism_Trigger_8008FD10(s32, Actor *);
extern void EventCam_Start_8004D3BC(s32);

// Like CamOnCount_Update_8009309C, but the count must exceed threshold (CamOnCount: reach it), there is no negative-watchEntry check, it also triggers target1 / target2 (unkE / unk10), eventCam 0 starts no camera, and in gameMode 0x13 it skips the camera and the freeze.
s32 Mechanism_CountEventUpdate_80140590(Actor *e)
{
    Mechanism *counter;
    s16 cam;

    switch (e->state) {
    case 0:
        counter = &D_800EC410_game.mechanisms[e->watchEntry];
        if (counter->unk16 > e->threshold) {
            if (D_800EC410_game.playerMode == 8) {
                e->state = 1;
            }
        }
        break;
    case 1:
        if (D_800EC410_game.playerMode == 0) {
            Mechanism_Trigger_8008FD10(e->target1, e);
            Mechanism_Trigger_8008FD10(e->target2, e);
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
