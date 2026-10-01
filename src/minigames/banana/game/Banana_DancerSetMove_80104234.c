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

void Banana_DancerSetMove_80104234(Struct80104234 *d, u8 move) {
    s32 one;

    one = 1;
    *(volatile u8 *)&d->unk248 = move;
    switch (d->unk248) {
    case 0:
        d->unk245 = 0;
        d->unk247 = 0;
        d->unk243 = 0;
        return;
    case 1:
        d->unk245 = one;
        return;
    case 2:
        d->unk247 = one;
        return;
    case 3:
        d->unk243 = one;
        return;
    }
}
