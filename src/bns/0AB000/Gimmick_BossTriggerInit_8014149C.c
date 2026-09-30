#include "ctx.h"

typedef struct Unk8014149C {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u16 unk8;
} Unk8014149C;

extern s32 Save_ProgressByte_8009648C(s32);

s32 Gimmick_BossTriggerInit_8014149C(Unk8014149C *self) {
    s16 mode;

    self->unk2 = self->unk8;
    self->unk6 = 0;
    mode = self->unk2;
    if (mode == 5) {
        if (Save_ProgressByte_8009648C(3) != mode) {
            self->unk2 = 2;
        }
    }
    return 0;
}
