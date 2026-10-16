#include "ctx.h"

typedef struct Unk8013EDB8 {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj (index into D_800EC410_game.roomObjs)
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 loopSE;                         // Sound_PlayLooped handle for SE 0x7D, -1 = none
} Unk8013EDB8;

s32 Gimmick_ShuttleInit_8013EDB8(Unk8013EDB8 *self) {
    self->loopSE = -1;
    self->state = 0;
    self->unk6 = 0;
    return 0;
}
