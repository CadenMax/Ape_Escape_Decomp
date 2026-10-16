#include "ctx.h"

typedef struct Unk8013D000 {
    s16 type;                           // SpawnEntry.type
    s16 state;                          // SpawnEntry.state (initial value from unk8)
    s16 roomObj;                        // SpawnEntry.roomObj
    s16 unk6; // 0x06
    u16 unk8; // 0x08
} Unk8013D000;

s32 Gimmick_BossEventInit_8013D000(Unk8013D000 *ev) {
    ev->unk6 = 0;
    ev->state = ev->unk8;
    return 0;
}
