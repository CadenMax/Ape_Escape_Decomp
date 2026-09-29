#include "ctx.h"

typedef struct Unk8013D6C4 {
    u8 unk00[0x24];
    u8 unk24[0x8E - 0x24];
    u8 unk8E;
} Unk8013D6C4;

extern void func_800585F0(Unk8013D6C4 *, s16, s32, s8);
extern void Obj_ApplyVelocity_80055510(Unk8013D6C4 *);
extern s16 func_8005848C(Unk8013D6C4 *, u8 *, s16, u8);

s16 func_8013D6C4(Unk8013D6C4 *arg0, s16 arg1, s16 arg2, s8 arg3) {
    func_800585F0(arg0, arg1, 0, arg3);
    Obj_ApplyVelocity_80055510(arg0);
    return func_8005848C(arg0, arg0->unk24, arg2, arg0->unk8E);
}
