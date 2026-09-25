#include "ctx.h"
extern u8 D_800AFFA8[];
extern u8 D_800B029C[];
extern void *D_800B01A8;
extern void func_8007D240(void *, void *, s32);
extern void func_8007D2FC(void *, void *);
extern void func_8005CA34(void);

void func_8005CA54(void) {
    void *p;
    void *q;

    q = D_800AFFA8;
    p = q;
    D_800B01A8 = q;
    func_8007D240(q, D_800B029C, 1);
    q = 0;
    func_8007D2FC(p, func_8005CA34);
}
