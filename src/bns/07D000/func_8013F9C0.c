#include "ctx.h"

typedef struct Entity {
    char unk00[0x9A];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    char unkA0[0x6];
    s16 unkA6;
} Entity;

extern void func_80057114(s32 x, s32 y, s32 z);

void func_8013F9C0(Entity *arg0, s32 arg1) {
    func_80057114(arg0->unk9A, arg0->unk9E, arg0->unkA6 + arg1);
}
