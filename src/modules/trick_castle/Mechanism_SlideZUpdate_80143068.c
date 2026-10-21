#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Anim {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state: 0 waiting, 1 sliding, 2 done
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // slide frame counter
    s16 watchEntry;                     // spawn entry whose state 1 starts the slide (and sets D_800AFB00_slideZFlag)
    s16 duration;                       // slide length in frames
    s16 offsetZ;                        // z distance of the slide from baseZ
} Anim;

extern Game D_800EC410_game;
extern s16 D_800AFB00_slideZFlag;

// D_800AFB00_slideZFlag (cleared by Mechanisms_ClearSavedStates, and by Mechanism_HideOnFlagInit when room 0x2D is entered by entrance 0) carries this across rooms: Mechanism_HideOnFlagInit (room 0x2D) and Mechanism_SpinOnFlagInit (room 0x2E) read it.
s32 Mechanism_SlideZUpdate_80143068(Anim *self) {
    RoomObj *obj;
    Mechanism *trigger;
    s32 duration;
    s16 timer;
    s32 state;
    s32 phase;

    obj = &D_800EC410_game.roomObjs[self->roomObj];
    phase = self->state;
    if (phase != 1) {
        if (phase < 2) {
            if (phase == 0) {
                trigger = &D_800EC410_game.mechanisms[self->watchEntry];
                state = trigger->state;
                if (state == 1) {
                    self->state = state;
                    self->timer = 0;
                    D_800AFB00_slideZFlag = state;
                }
            }
        }
    } else {
        duration = self->duration;
        self->timer = self->timer + 1;
        timer = self->timer;
        if (duration < timer) {
            self->state = 2;
            self->timer = 0;
            obj->z = obj->baseZ + self->offsetZ;
        } else {
            obj->z = obj->baseZ + (timer * self->offsetZ) / duration;
        }
    }

    return 0;
}
