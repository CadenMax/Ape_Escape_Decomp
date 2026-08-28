#include "ctx.h"

typedef struct Entity {
    char pad0[0xAC];
    s16 unkAC;
    char padAE[0xC2 - 0xAE];
    s16 unkC2;
    char padC4[2];
    s16 unkC6;
} Entity;

extern s16 func_8002FC40(s32);
extern s16 func_8002FB70(s32);

void func_8013EBC0(Entity *arg0) {
    s32 angle;
    s32 q;

    angle = arg0->unkAC + 0xC00;
    q = angle / 0x1000;
    q = angle - q * 0x1000;
    arg0->unkC2 = func_8002FC40(q);
    arg0->unkC6 = func_8002FB70(q);
}
