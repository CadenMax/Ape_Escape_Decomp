#include "ctx.h"

typedef struct Actor {
    u8 pad[0x96];
    s16 unk96;
    u8 pad2[0x12];
    s16 unkAA;
} Actor;

extern void func_80055A08(Actor *, s32);
extern s32 func_8002FB70(s16);
extern int abs(int);

void func_801405F8(Actor *arg0, s32 arg1, s32 arg2) {
    s32 temp;

    func_80055A08(arg0, 0x3C);
    if (arg2 < abs(arg1)) {
        temp = arg2;
        if (arg1 <= 0) {
            temp = -temp;
        }
        arg1 = temp;
    }
    arg0->unk96 = (s16)(arg1 + ((func_8002FB70(arg0->unkAA) * 0x1E) >> 0xC));
}
