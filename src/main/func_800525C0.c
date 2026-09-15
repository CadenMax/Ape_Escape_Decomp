#include "ctx.h"

typedef struct {
    u8 pad0[0x81];
    u8 unk81;
} Actor;

typedef struct {
    u8 pad0[0x24];
    u16 unk24;
} Hit;

extern s8 D_800E78A8;

s32 func_800525C0(Actor *arg0, Hit *arg1) {
    s32 value;

    if (D_800E78A8 != 0) {
        value = arg0->unk81 - (arg1->unk24 & 0xF);
        if (value <= 0) {
            arg0->unk81 = 0;
            return 1;
        }
        arg0->unk81 = value;
    }
    return 0;
}
