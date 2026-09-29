#include "ctx.h"

typedef struct Actor {
    u8 pad[0x7C];
    s8 unk7C;
} Actor;

extern void func_80057524(Actor *, s32, s32, s32, s32);
extern void func_8013DB44(Actor *);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_80051EB8(Actor *, s32);
extern void func_800881F8(s32);
extern u8 D_800E7860[];

void func_8013E11C(Actor *arg0) {
    func_80057524(arg0, 6, 0, 0x80, 0);
    func_8013DB44(arg0);
    Obj_PlaySE_80055424(arg0, 0x4D);
    D_800E7860[1]--;
    func_80051EB8(arg0, 0);
    if (arg0->unk7C != -1) {
        func_800881F8(arg0->unk7C);
    }
}
