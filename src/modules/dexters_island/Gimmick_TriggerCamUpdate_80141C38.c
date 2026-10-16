#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 timer;                          // frames since the camera started; the SE stops at 0x59
    s16 watchEntry;                     // spawn entry whose state 1 starts the camera (< 0 = disabled)
    s16 eventCam;                       // event camera number + 1
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 loopSE;                         // loop SE 0x7C handle
} Actor;

extern Game D_800EC410_game;

extern void EventCam_Start_8004D3BC(s32);
extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void Sound_StopSE_80088144(s32, s32);

s32 Gimmick_TriggerCamUpdate_80141C38(Actor *p) {
    s16 idx;
    s16 st;
    s32 tmp;
    s16 tmr;
    SpawnEntry *e;

    idx = p->watchEntry;
    if (idx < 0) {
        return 0;
    }
    st = p->state;
    if (st != 1) {
        if (st < 2) {
            if (st == 0) {
                e = (SpawnEntry *)((u8 *)D_800EC410_game.gimmickEntries + idx * 24);
                tmp = e->state;
                if (tmp == 1) {
                    p->state = tmp;
                    EventCam_Start_8004D3BC(p->eventCam - 1);
                    D_800EC410_game.freezeFlags = 3;
                    p->timer = 0;
                    p->loopSE = Sound_PlayLooped_800879B8(0, 0x7C);
                    Sound_PlaySE_800878D0(0x74);
                }
            }
        }
    } else {
        tmr = p->timer + 1;
        p->timer = tmr;
        if (tmr >= 0x59) {
            Sound_StopSE_80088144(0x7C, p->loopSE);
            p->state = 2;
        }
    }
    return 0;
}
