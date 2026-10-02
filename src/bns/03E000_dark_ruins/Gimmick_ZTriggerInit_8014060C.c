#include "ctx.h"

typedef struct Unk8014060C {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 unk4;
    s16 unk6;
} Unk8014060C;

s32 Gimmick_ZTriggerInit_8014060C(Unk8014060C *g) {
    g->unk6 = 0;
    g->state = 0;
    return 0;
}
