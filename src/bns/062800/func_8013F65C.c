#include "ctx.h"

typedef struct Actor {
    char pad0[0x7C];
    s8 unk7C;
} Actor;

extern u8 D_800E7860[];

extern void func_80057524(Actor *, int, int, int, int);
extern void func_8013F1CC(Actor *);
extern void Obj_PlaySE_80055424(Actor *, int);
extern void func_80051EB8(Actor *, int);
extern void func_800881F8(int);

void func_8013F65C(Actor *arg0) {
    func_80057524(arg0, 6, 0, 0x80, 0);
    func_8013F1CC(arg0);
    Obj_PlaySE_80055424(arg0, 0x4D);
    D_800E7860[1] = D_800E7860[1] - 1;
    func_80051EB8(arg0, 0);
    if (arg0->unk7C != -1) {
        func_800881F8(arg0->unk7C);
    }
}
