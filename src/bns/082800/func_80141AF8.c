#include "ctx.h"

typedef struct Unk80141AF8 {
    u8 pad0[0xA8];
    u16 unkA8;
    u8 padAA[0xE2 - 0xAA];
    u16 unkE2;
} Unk80141AF8;

extern void func_80056DE4(void *, s32, s32, s32);
extern void func_80055738(Unk80141AF8 *, s16, s16, s16, s32);
extern void func_8005698C(Unk80141AF8 *);
extern s32 func_80055390(Unk80141AF8 *, s32);
extern void Obj_ApplyVelocity_80055510(Unk80141AF8 *);

void func_80141AF8(Unk80141AF8 *arg0, s16 arg1, s16 arg2, s16 arg3) {
    if (arg0->unkE2 & 1) {
        func_80056DE4(arg0, 0x1E, 0x14, 0);
    }
    func_80055738(arg0, arg1, arg2, arg3, (s32) (arg0->unkA8 << 0x10) >> 0x13);
    func_8005698C(arg0);
    if (func_80055390(arg0, 0) == 0) {
        Obj_ApplyVelocity_80055510(arg0);
    }
}
