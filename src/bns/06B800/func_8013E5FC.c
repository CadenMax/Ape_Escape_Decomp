#include "ctx.h"

typedef struct Actor {
    char unk00[0x7C];
    s8 unk7C;
} Actor;

extern void func_800881F8(s32);

void func_8013E5FC(Actor *arg0) {
    func_800881F8(arg0->unk7C);
}
