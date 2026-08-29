#include "ctx.h"

typedef struct Actor {
    char pad0[0x60];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char pad66[0xAC - 0x66];
    s16 unkAC;
    s16 unkAE;
    s16 unkB0;
} Actor;

extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

void func_80141BB0(Actor *arg0) {
    s16 temp;

    temp = (arg0->unkAC + arg0->unkB0) % 0x1000;
    arg0->unkAC = temp;
    arg0->unk60 = func_8002FC40(temp);
    arg0->unk64 = func_8002FB70(arg0->unkAC);
    arg0->unkAE = 0;
}
