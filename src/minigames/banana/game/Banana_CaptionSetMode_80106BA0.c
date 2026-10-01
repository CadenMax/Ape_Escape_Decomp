#include "ctx.h"

typedef struct S_80106BA0 {
    char pad0[0x2C54];
    s32 unk2C54;
    s32 unk2C58;
    u8 unk2C5C;
    char pad2C5D[3];
    u8 unk2C60;
} S_80106BA0;

void Banana_CaptionSetMode_80106BA0(S_80106BA0 *self, u8 mode) {
    *(volatile u8 *)&self->unk2C5C = mode;
    if (self->unk2C5C == 1) {
        self->unk2C60 = 0;
        self->unk2C58 = self->unk2C54;
    }
}
