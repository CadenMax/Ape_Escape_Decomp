#include "ctx.h"

typedef struct Actor8013DFEC {
    char unk00[0x50];
    u32 unk50;
    char unk54[0xDC - 0x54];
    s8 unkDC;
} Actor8013DFEC;

extern void func_8013DF40(Actor8013DFEC *);
extern s32 func_8005830C(Actor8013DFEC *, s32);

s32 func_8013DFEC(Actor8013DFEC *arg0) {
    if ((arg0->unk50 >> 0x1C) == 0xB) {
        func_8013DF40(arg0);
    } else if (func_8005830C(arg0, 0) == 6) {
        func_8013DF40(arg0);
        arg0->unkDC = 0x63;
    } else {
        return 0;
    }
    return 1;
}
