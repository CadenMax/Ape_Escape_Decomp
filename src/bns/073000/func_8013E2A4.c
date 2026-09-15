#include "ctx.h"

typedef struct {
    u8 pad0[0x8];
    s16 unk8;
    s16 unkA;
} Sub;

typedef struct {
    u8 pad0[0x74];
    Sub *unk74;
    Sub *unk78;
} Actor;

void func_8013E2A4(Actor *arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0->unk74->unk8 = 0x10;
        arg0->unk74->unkA = 0xCA;
        arg0->unk78->unk8 = 0x11;
        arg0->unk78->unkA = 0;
    } else {
        arg0->unk74->unk8 = 0x11;
        arg0->unk74->unkA = 0xD7;
        arg0->unk78->unk8 = 0x11;
        arg0->unk78->unkA = 0xD9;
    }
}
