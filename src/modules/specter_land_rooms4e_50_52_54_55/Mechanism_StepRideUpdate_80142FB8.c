#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // frames since Spike stepped on
    s16 runFrames;                      // frames the object runs (flags mode 2), then back to mode 1
} Actor;

extern Game D_800EC410_game;
extern s16 D_800EC2F8_playerFloorObj;

extern s32 Save_ProgressByte_8009648C(s32);
extern void Player_SetMode_8007B3D4(s32);

s32 Mechanism_StepRideUpdate_80142FB8(Actor *self) {
    s16 idx;
    s16 state;
    RoomObj *obj;

    if (Save_ProgressByte_8009648C(3) == 5) {
        return 0;
    }

    idx = self->roomObj;
    state = self->state;
    obj = &D_800EC410_game.roomObjs[idx];

    switch (state) {
    case 0:
        if (D_800EC2F8_playerFloorObj == idx) {
            self->state = 1;
            self->timer = 0;
            obj->flags = (obj->flags & 0xFFF0) | 2;
            Player_SetMode_8007B3D4(0xB);
            D_800EC410_game.freezeFlags = 0;
        }

        return 0;
    case 1:
        self->timer = self->timer + 1;
        if (self->timer >= self->runFrames) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
        }

        return 0;
    }

    return 0;
}
