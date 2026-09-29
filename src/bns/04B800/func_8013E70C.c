#include "ctx.h"

typedef struct {
    char pad[0x9A];
    short unk9A;
    short unk9C;
    short unk9E;
    short unkA0;
    short unkA2;
    short unkA4;
    short unkA6;
} Entity8013E70C;

extern void Player_WithinXZ_80057114(int, int, int);

void func_8013E70C(Entity8013E70C *arg0) {
    Player_WithinXZ_80057114(arg0->unk9A, arg0->unk9E, arg0->unkA6);
}
