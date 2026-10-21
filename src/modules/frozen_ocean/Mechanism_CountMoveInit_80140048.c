#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state, zeroed at init
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 holdTimer;                      // frames left holding at threshold (state 1); state 2 when < 0
    s16 watchEntry;                     // spawn entry whose count the platform's level follows (-1 = none, count 0)
    u16 threshold;                      // count at which the level stops and holds; Init writes it into the watched entry's unk6
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 level;                          // current level (follows the watched count, clamped to threshold, 0 = rest)
    u16 restY;                          // the room object's y at init; y = restY + levelStepY * level, so the y at level 0 (state 2 decays level to 0)
} Arg;

extern Game D_800EC410_game;
extern s16 D_80141B3C_countMoveSe;

s32 Mechanism_CountMoveInit_80140048(Arg *self) {
    RoomObj *obj;
    Mechanism *e;
    s32 idx;

    obj = &D_800EC410_game.roomObjs[self->roomObj];
    obj->phase = 0;
    self->state = 0;
    self->holdTimer = 0;
    self->level = 0;
    D_80141B3C_countMoveSe = -1;
    self->restY = obj->y;
    idx = self->watchEntry;
    if (idx >= 0) {
        e = &D_800EC410_game.mechanisms[idx];
        e->unk6 = self->threshold;
    }

    return 0;
}
