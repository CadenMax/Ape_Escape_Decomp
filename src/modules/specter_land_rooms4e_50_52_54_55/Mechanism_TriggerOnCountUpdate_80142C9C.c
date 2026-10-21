#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state: 0 waiting for count > threshold with playerMode 8, 1 waiting for playerMode 0, 2 done
    s16 unk4;
    s16 unk6;
    s16 countEntry;                     // spawn entry whose count is tested
    s16 threshold;                      // count that must be exceeded
    s16 eventCam;                       // event camera number + 1, 0 = none
    s16 target;                         // first spawn entry triggered
    s16 target2;                        // second spawn entry triggered
} Actor;

extern Game D_800EC410_game;

extern void Mechanism_Trigger_8008FD10(s32, Actor *);
extern void EventCam_Start_8004D3BC(s32);

s32 Mechanism_TriggerOnCountUpdate_80142C9C(Actor *self) {
    Mechanism *e;
    s16 cam;

    if (self->state != 1) {
        if (self->state < 2) {
            if (self->state == 0) {
                e = &D_800EC410_game.mechanisms[self->countEntry];
                if (e->unk16 > self->threshold) {
                    if (D_800EC410_game.playerMode == 8) {
                        self->state = 1;
                    }
                }
            }
        }
    } else {
        if (D_800EC410_game.playerMode == 0) {
            Mechanism_Trigger_8008FD10(self->target, self);
            Mechanism_Trigger_8008FD10(self->target2, self);
            cam = self->eventCam;
            if (cam > 0) {
                EventCam_Start_8004D3BC(cam - 1);
                D_800EC410_game.freezeFlags = 7;
            }

            self->state = 2;
        }
    }

    return 0;
}
