#include "ctx.h"

typedef struct UnkStruct8013EFA0 {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj (index into D_800EC410_game.roomObjs)
    s16 timer;                          // wobble countdown, loaded from unkA on a hit
} UnkStruct8013EFA0;

s32 Gimmick_WobbleOnHitInit_8013EFA0(UnkStruct8013EFA0 *self) {
    self->state = 0;
    self->timer = 0;
    return 0;
}
