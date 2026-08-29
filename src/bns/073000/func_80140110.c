#include "ctx.h"

typedef struct Actor {
    char pad[0x60];
    int unk60;
    char pad64[0x14];
    int unk78;
} Actor;

extern u32 D_800EC410;
extern u8 D_80141224[];
extern void func_800702E4(int a, u8 *b, int c, int d, void *e);

void func_80140110(Actor *arg0) {
    Actor *p = arg0;
    int tmp = p->unk78;
    if (D_800EC410 & 1) {
        func_800702E4(tmp, D_80141224, 1, 0, &p->unk60);
    }
}
