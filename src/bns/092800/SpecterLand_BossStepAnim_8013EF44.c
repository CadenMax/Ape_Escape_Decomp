#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} Range;

typedef struct {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x16];
    Range *unk74;
    u16 unk78;
    u8 unk7A;
    u8 unk7B;
} Actor;

void SpecterLand_BossStepAnim_8013EF44(Actor *self) {
    self->unk5C++;
    if (self->unk5C == self->unk74[self->unk78].unk2) {
        self->unk7A = 0;
    }
    if (self->unk74[self->unk78].unk2 < self->unk5C) {
        if (self->unk7B == 1) {
            self->unk5C = self->unk5C - 1;
        } else {
            self->unk5C = self->unk74[self->unk78].unk0;
        }
    }
}
