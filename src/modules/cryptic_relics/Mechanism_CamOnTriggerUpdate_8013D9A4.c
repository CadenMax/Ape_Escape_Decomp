#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ent {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    u8 pad4[4];
    s16 watchEntry;                     // spawn entry whose state 1 starts the event camera (< 0 = none)
    s16 eventCam;                       // event camera number + 1
} Ent;

extern Game D_800EC410_game;
extern void EventCam_Start_8004D3BC(s32, Ent *);

s32 Mechanism_CamOnTriggerUpdate_8013D9A4(Ent *e) {
    s16 trigIdx;
    s32 state;
    s32 offset;
    Mechanism *trigger;

    trigIdx = e->watchEntry;
    if (trigIdx < 0) {
        return 0;
    }

    if (e->state != 0) {
        return 0;
    }

    trigger = D_800EC410_game.mechanisms;
    offset = trigIdx * 24;
    trigger = (Mechanism *)((u8 *)trigger + offset);
    state = trigger->state;
    if (state == 1) {
        e->state = state;
        EventCam_Start_8004D3BC(e->eventCam - 1, e);
        D_800EC410_game.freezeFlags = 3;
    }

    return 0;
}
