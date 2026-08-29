#include "ctx.h"

typedef struct Struct8013DB70 {
    char unk00[0x60];
    s32 unk60;
    char unk64[0x14];
    s32 unk78;
} Struct8013DB70;

extern u32 D_800EC410;
extern s32 D_80144070;
extern void func_800702E4(s32 arg0, s32 *arg1, s32 arg2, s32 arg3, s32 *arg4);

void func_8013DB70(Struct8013DB70 *arg0) {
    Struct8013DB70 *p = arg0;
    s32 v = p->unk78;

    if (D_800EC410 & 1) {
        func_800702E4(v, &D_80144070, 1, 0, &p->unk60);
    }
}
