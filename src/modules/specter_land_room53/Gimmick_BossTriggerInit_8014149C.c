#include "ctx.h"

typedef struct Unk8014149C {
    s16 type;                           // SpawnEntry.type
    s16 state;                          // SpawnEntry.state: loaded from unk8; a 5 becomes 2 unless Save_ProgressByte(3) is 5
    s16 roomObj;                        // SpawnEntry.roomObj
    s16 unk6;
    u16 unk8;
} Unk8014149C;

extern s32 Save_ProgressByte_8009648C(s32);

s32 Gimmick_BossTriggerInit_8014149C(Unk8014149C *self) {
    s16 mode;

    self->state = self->unk8;
    self->unk6 = 0;
    mode = self->state;
    if (mode == 5) {
        if (Save_ProgressByte_8009648C(3) != mode) {
            self->state = 2;
        }
    }
    return 0;
}
