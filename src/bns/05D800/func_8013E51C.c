#include "ctx.h"

typedef struct Unk8013E51C {
    u8 pad00[0x28];
    s32 unk28;
    u8 pad2C[0x96 - 0x2C];
    s16 unk96;
    u8 pad98[0xA8 - 0x98];
    s16 unkA8;
} Unk8013E51C;

extern u32 D_800EC410;
extern s32 func_8002FB70(s32);
extern void func_8013E46C(s16*, s16*, s32, s32, s32);

void func_8013E51C(Unk8013E51C* self, s32 arg1) {
    s32 d;

    d = (func_8002FB70((s32) ((D_800EC410 % 60) * 4096 / 60)) * 50) >> 12;
    func_8013E46C(&self->unkA8, &self->unk96, arg1 - self->unk28 + d, 0x14, 4);
}
