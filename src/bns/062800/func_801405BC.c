#include "ctx.h"

typedef struct Actor {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0x32 - 0x6];
    u8 unk32;
    u8 unk33;
    u8 pad34[4];
    s32 unk38;
    u8 pad3C[4];
    s32 unk40;
} Actor;

extern u16 D_800AE9D0;
extern void Obj_PlaySE_80055424(Actor *, s32);

void func_801405BC(Actor *arg0, u8 arg1) {
    u16 rnd;

    rnd = (D_800AE9D0 * 5) + 1;
    D_800AE9D0 = rnd;
    if (((rnd >> 8) & arg1) == 0) {
        Obj_PlaySE_80055424(arg0, 0x5B);
    }
}
