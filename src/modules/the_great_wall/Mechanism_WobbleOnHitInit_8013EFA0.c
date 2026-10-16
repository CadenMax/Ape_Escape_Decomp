#include "ctx.h"

typedef struct UnkStruct8013EFA0 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 timer;                          // wobble countdown, loaded from unkA on a hit
} UnkStruct8013EFA0;

s32 Mechanism_WobbleOnHitInit_8013EFA0(UnkStruct8013EFA0 *self) {
    self->state = 0;
    self->timer = 0;
    return 0;
}
