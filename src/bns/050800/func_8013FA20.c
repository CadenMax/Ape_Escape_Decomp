#include "ctx.h"

typedef struct Actor {
    u8 unk00[0x80];
    u8 unk80;
    u8 pad81[0x27];
    s16 unkA8;
    u8 padAA[0x36];
    s32 unkE0;
} Actor;

void func_8013FA20(Actor *arg0) {
    arg0->unk80 = 3;
    arg0->unkA8 = 0;
    arg0->unkE0 |= 0x10000;
}
