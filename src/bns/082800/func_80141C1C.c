#include "ctx.h"

typedef struct Actor {
    char unk00[0x9A];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
} Actor;

extern int func_80055738(Actor *, s16, s16, s16, int);
extern void Obj_ApplyVelocity_80055510(Actor *);
extern void func_80141BB0(Actor *);

void func_80141C1C(Actor *arg0) {
    if (func_80055738(arg0, arg0->unk9A, arg0->unk9C, arg0->unk9E, 0xA) == 0) {
        Obj_ApplyVelocity_80055510(arg0);
        return;
    }
    func_80141BB0(arg0);
}
