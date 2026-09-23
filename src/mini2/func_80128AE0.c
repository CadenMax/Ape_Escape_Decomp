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

extern Struct800F5B80 D_8016F3F8[];
extern u8 *D_80170F48;

extern void func_801280E0(s32, s32);
extern void func_80128780(s32);
extern s16 func_80126A54(s16, s16, u16, s16);

s32 func_80128AE0(s16 arg0, s16 arg1, s16 arg2) {
    s32 idx;
    Struct800F5B80 *p;
    u8 *ptr;
    s16 ret;

    p = D_8016F3F8;
    idx = arg0;
    p = &p[idx];
    ptr = p->unk10;
    D_80170F48 = ptr;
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
                func_801280E0(idx, 0);
                func_80128780(idx);
                p->unk36 = 0;
            }
            ret = func_80126A54(arg0, arg1, 0xFFFF, arg2);
            goto done;
        }
    }
    ret = -1;
done:
    return ret;
}
