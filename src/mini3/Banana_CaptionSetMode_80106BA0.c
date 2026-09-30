#include "ctx.h"

typedef struct S_80106BA0 {
    char pad0[0x2C54];
    s32 unk2C54;
    s32 unk2C58;
    u8 unk2C5C;
    char pad2C5D[3];
    u8 unk2C60;
} S_80106BA0;

void Banana_CaptionSetMode_80106BA0(S_80106BA0 *arg0, u8 arg1) {
    *(volatile u8 *)&arg0->unk2C5C = arg1;
    if (arg0->unk2C5C == 1) {
        arg0->unk2C60 = 0;
        arg0->unk2C58 = arg0->unk2C54;
    }
}
