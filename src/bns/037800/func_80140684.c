#include "ctx.h"

typedef struct Actor {
    char pad[0x28];
    s32 unk28;
} Actor;

extern s32 D_800EC2C8;
extern void func_80055C20(Actor *, s32);
extern void func_801405F8(Actor *, s32, s32);
extern void Obj_ApplyVelocity_80055510(Actor *);

void func_80140684(Actor *arg0) {
    s32 temp;
    func_80055C20(arg0, 0x12);
    temp = arg0->unk28 + 0x100;
    func_801405F8(arg0, (D_800EC2C8 - temp) >> 3, 0x32);
    Obj_ApplyVelocity_80055510(arg0);
}
