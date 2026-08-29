#include "ctx.h"

typedef struct Actor {
    char unk00[0x60];
    /* 0x60 */ int unk60;
    char unk64[0x78 - 0x64];
    /* 0x78 */ int unk78;
} Actor;

extern int D_800EC410;
extern int D_80141A50;
extern void func_800702E4(int, int *, int, int, int *);

void func_8013DBB8(Actor *arg0) {
    int x = arg0->unk78;

    if (D_800EC410 & 1) {
        func_800702E4(x, &D_80141A50, 1, 0, &arg0->unk60);
    }
}
