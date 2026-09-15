#include "ctx.h"

typedef struct {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x21];
    u8 unk7F;
    u8 pad80[0x8];
    u16 *unk88;
} Actor;

void func_8013EB58(Actor *arg0) {
    switch (arg0->unk7F) {
    case 6:
        arg0->unk7F = 5;
        arg0->unk5C = arg0->unk88[10];
        break;
    case 5:
        arg0->unk7F = 1;
        arg0->unk5C = arg0->unk88[2];
        break;
    case 1:
        arg0->unk7F = 2;
        arg0->unk5C = arg0->unk88[4];
        break;
    }
}
