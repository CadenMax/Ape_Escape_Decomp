#include "ctx.h"

typedef struct Struct80104234 {
    u8 pad[0x243];
    u8 unk243;
    u8 unk244;
    u8 unk245;
    u8 unk246;
    u8 unk247;
    u8 unk248;
} Struct80104234;

void Banana_DancerSetMove_80104234(Struct80104234 *arg0, u8 arg1) {
    s32 one;

    one = 1;
    *(volatile u8 *)&arg0->unk248 = arg1;
    switch (arg0->unk248) {
    case 0:
        arg0->unk245 = 0;
        arg0->unk247 = 0;
        arg0->unk243 = 0;
        return;
    case 1:
        arg0->unk245 = one;
        return;
    case 2:
        arg0->unk247 = one;
        return;
    case 3:
        arg0->unk243 = one;
        return;
    }
}
