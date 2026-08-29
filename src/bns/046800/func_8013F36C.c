#include "ctx.h"

typedef struct Actor {
    u8 unk00[0x8F];
    u8 unk8F;
} Actor;

extern void func_8013EE30(Actor *, s32, s32);
extern void func_80055424(Actor *, s32);

void func_8013F36C(Actor *arg0) {
    arg0->unk8F++;
    if ((u8)arg0->unk8F < 2) {
        func_8013EE30(arg0, 0x46, 0xA0);
        func_80055424(arg0, 0x4B);
    } else {
        func_80055424(arg0, 0x48);
    }
}
