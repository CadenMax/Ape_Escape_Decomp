#include "ctx.h"

typedef struct Entity {
    char pad0[0x9A];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
} Entity;

extern void func_80057114(s16 a, s16 b, s16 c);

void func_8013E9C8(Entity *arg0) {
    func_80057114(arg0->unk9A, arg0->unk9E, arg0->unkA6);
}
