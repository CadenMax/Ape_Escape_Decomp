#include "ctx.h"

typedef struct Unk801415D4 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // frames since the crash (Mechanism_RideObstacleUpdate)
} Unk801415D4;

s32 Mechanism_RideObstacleInit_801415D4(Unk801415D4 *self) {
    self->timer = 0;
    return 0;
}
