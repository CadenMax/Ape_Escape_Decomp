#include "ctx.h"

typedef struct Actor {
    u8 unk00[0x80];
    u8 unk80;
    u8 pad81[0x5F];
    s32 unkE0;
} Actor;

extern void func_80055424(Actor *, s32);
extern void func_800558AC(Actor *, s32);

void func_8013DE38(Actor *arg0) {
    arg0->unk80 = 2;
    func_80055424(arg0, 0x6F);
    arg0->unkE0 &= ~1;
    func_800558AC(arg0, 0xA);
}
