#include "ctx.h"

typedef struct Actor {
    char unk00[0x24];
    char unk24[0xE0 - 0x24];
    u32 unkE0;
} Actor;

extern u16 D_800AE9D0;
extern void func_80070BD0(void *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);

void func_8014015C(Actor *arg0) {
    u32 temp;

    if (!((arg0->unkE0 >> 2) & 1)) {
        func_80070BD0(&arg0->unk24, 1, 0, 0x64);
    }
    temp = (D_800AE9D0 * 5) + 1;
    D_800AE9D0 = temp;
    if (!((temp >> 8) & 0xF)) {
        Obj_PlaySE_80055424(arg0, 0x5B);
    }
}
