#include "ctx.h"

typedef struct Struct800F5B80 {
    u8 pad00[0x10];
    u8 *unk10;
    u8 pad14[0x11];
    u8 unk25;
    u8 pad26[0x10];
    u8 unk36;
    u8 pad37[0xE9];
} Struct800F5B80;

extern Struct800F5B80 D_8017EBB8[];
extern u8 *D_80180708;

extern void func_80133C00(s32, s32);
extern void func_801342A0(s32);
extern s16 func_80132574(s16, s16, u16, s16);

s32 func_80134600(s16 arg0, s16 arg1, s16 arg2) {
    s32 idx;
    Struct800F5B80 *p;
    u8 *ptr;
    s16 ret;

    p = D_8017EBB8;
    idx = arg0;
    p = &p[idx];
    ptr = p->unk10;
    D_80180708 = ptr;
    if (arg1 < 0x100) {
        if (arg2 < 0x80) {
            if (p->unk25 != 0) {
                if (p->unk25 != 1) {
                    ret = -1;
                    goto done;
                }
                if (*ptr >= arg2) {
                    ret = -1;
                    goto done;
                }
                p->unk36 = 0;
            } else {
                func_80133C00(idx, 0);
                func_801342A0(idx);
                p->unk36 = 0;
            }
            ret = func_80132574(arg0, arg1, 0xFFFF, arg2);
            goto done;
        }
    }
    ret = -1;
done:
    return ret;
}
