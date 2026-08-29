#include "ctx.h"

extern void func_800702E4(int, void *, int, int, void *);
extern int D_80141278;

typedef struct {
    char unk00[0x60];
    char unk60[0x18];
    int unk78;
} Actor;

void func_801400D4(Actor *arg0) {
    int x;
    x = arg0->unk78;
    func_800702E4(x, &D_80141278, 1, 0, &arg0->unk60);
}
