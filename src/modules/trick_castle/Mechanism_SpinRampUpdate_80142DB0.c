#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Anim {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state: 0 waiting, 1 ramping, 2 done
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // ramp frame counter
    s16 watchEntry;                     // spawn entry whose state 2 starts the ramp
    s16 mode;                           // 1 ramps RoomObj.unk2E; 2 also switches the object to kind 3 (kind |= 0x103, mode 2, unk1C = 2, unk36 = 0, phase converted) and ramps unk2C
    s16 rampEnd;                        // end value of the ramp (360 down to abs(rampEnd)), negated when rampEnd < 0; the Init writes it straight in when the watched entry is already at state 3; unk2C/unk2E are spin periods in frames for kinds 2-5 with shape 0x3000 (include/roomobj.h)
    s16 duration;                       // ramp length in frames
} Anim;

extern Game D_800EC410_game;
s32 Mechanism_SpinRampUpdate_80142DB0(Anim *self) {
    RoomObj *obj;
    Mechanism *trigger;
    s32 angle;
    s32 spin;

    obj = &D_800EC410_game.roomObjs[self->roomObj];

    switch (self->state) {
    case 0:
        trigger = &D_800EC410_game.mechanisms[self->watchEntry];
        if (trigger->state == 2) {
            self->state = 1;
            self->timer = 0;

            if (self->mode == 2) {
                obj->unk1C = 2;
                obj->unk36 = 0;
                obj->kind |= 0x103;
                obj->flags = (obj->flags & 0xFFF0) | 2;
                angle = obj->phase * 2;
                obj->phase = angle / 360;
            }
        }
        break;
    case 1:
        self->timer++;
        if (self->duration < self->timer) {
            self->state = 2;
            self->timer = self->duration;
        }

        if (self->mode == 1) {
            obj->unk2E = 360 - (self->timer * (360 - __builtin_abs(self->rampEnd))) / self->duration;

            if (self->rampEnd < 0) {
                spin = obj->unk2E;
                obj->unk2E = -spin;
            }
        } else if (self->mode == 2) {
            obj->unk2C = 360 - (self->timer * (360 - __builtin_abs(self->rampEnd))) / self->duration;

            if (self->rampEnd < 0) {
                spin = obj->unk2C;
                obj->unk2C = -spin;
            }
        }
        break;
    case 2:
        break;
    }

    return 0;
}
