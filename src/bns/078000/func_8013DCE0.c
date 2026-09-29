#include "ctx.h"

typedef struct Actor {
    char unk00[0x24];
    u8 unk24[0xBC];
    u32 unkE0;
} Actor;

extern u16 D_800AE9D0;
extern void func_80070BD0(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void Obj_PlaySE_80055424(Actor *arg0, s32 arg1);

void func_8013DCE0(Actor *arg0) {
    u16 temp;

    if (!((arg0->unkE0 >> 2) & 1)) {
        func_80070BD0(&arg0->unk24, 1, 0, 0x64);
    }
    temp = (D_800AE9D0 * 5) + 1;
    D_800AE9D0 = temp;
    if (!((temp >> 8) & 0xF)) {
        Obj_PlaySE_80055424(arg0, 0x5B);
    }
}
