#include "ctx.h"

typedef struct Unk80140264 {
    s16 unk0; // 0x0
    s16 state;                          // SpawnEntry.state
    s16 unk4; // 0x4
    s16 unk6; // 0x6
    u16 unk8;                           // start state: Init copies it to state (where the value comes from is unverified)
} Unk80140264;

s32 Gimmick_FightCutscenesInit_80140264(Unk80140264 *e) {
    e->unk6 = 0;
    e->state = e->unk8;
    return 0;
}
