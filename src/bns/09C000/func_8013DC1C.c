#include "ctx.h"

typedef struct Actor {
    u8 unk00[0x5C];
    s16 unk5C;
    u8 unk5E[0x7F - 0x5E];
    s8 unk7F;
    u8 unk80[0x88 - 0x80];
    u16 *unk88;
    u8 unk8C[0xA0 - 0x8C];
    s16 unkA0;
    u8 unkA2[0xB0 - 0xA2];
    s16 unkB0;
    u8 unkB2[0xE0 - 0xB2];
    u32 unkE0;
} Actor;

extern u16 D_800EC410[];

extern s32 Save_ProgressByte_8009648C(s32);
extern s32 func_8005BB7C(s32);
extern void func_80051EB8(Actor *, s32);
extern void func_8005698C(Actor *);

void func_8013DC1C(Actor *self) {
    if (((self->unkE0 >> 3) & 1) == 0) {
        self->unkA0 = 0x64;
        self->unkB0 = 0x5B;
        self->unk7F = 0;
        self->unkE0 &= ~0x1000;
        self->unk5C = *self->unk88;
        self->unkE0 |= 8;
    }
    if ((Save_ProgressByte_8009648C(5) >= 5) ||
        ((func_8005BB7C(6) >= 5) && (D_800EC410[0x4097] == 0x4C))) {
        func_80051EB8(self, 0);
    } else {
        func_8005698C(self);
    }
}
