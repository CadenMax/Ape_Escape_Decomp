#include "ctx.h"

typedef struct Unk801415D4 {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 timer;                          // frames since the crash (Gimmick_RideObstacleUpdate)
} Unk801415D4;

s32 Gimmick_RideObstacleInit_801415D4(Unk801415D4 *self) {
    self->timer = 0;
    return 0;
}
