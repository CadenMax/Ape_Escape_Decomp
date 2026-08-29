#include "ctx.h"

typedef struct Actor {
    char unk00[0x60];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    char unk66[0xAC - 0x66];
    s16 unkAC;
} Actor;

extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);
extern void func_8013D770(Actor *);

void func_8013D850(Actor *arg0) {
    s16 angle;

    angle = (arg0->unkAC + 0x800) % 0x1000;
    arg0->unkAC = angle;
    arg0->unk60 = func_8002FC40(angle);
    arg0->unk64 = func_8002FB70(arg0->unkAC);
    func_8013D770(arg0);
}
