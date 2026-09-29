#include "ctx.h"

typedef struct Unk801408C8 {
    u8 unk00[0x60];
    s16 unk60;
    s16 unk62;
    s16 unk64;
} Unk801408C8;

extern void func_80057524(Unk801408C8 *, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Unk801408C8 *, s32);
extern void func_800553EC(Unk801408C8 *, s32);

void func_801408C8(Unk801408C8 *arg0, s32 arg1) {
    func_80057524(arg0, 5, (s16)(-((arg0->unk64 * 65) >> 11) * arg1), 0,
                  (s16)(((arg0->unk60 * 65) >> 11) * arg1));
    Obj_PlaySE_80055424(arg0, 0xB7);
    func_800553EC(arg0, 0);
}
