#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void func_80072078(void *);
extern void func_8007CE24(void *);

s32 func_80033088(void) {
    Monkey *sp;
    u32 flags;
    s32 ret;

    sp = D_800B4DC8_curMonkey;
    flags = sp->unk24C;
    if (((flags >> 1) & 1) == 0) {
        ret = 0;
    } else {
        sp->unk24C = flags & ~2;
        func_80072078(&sp->posX);
        func_8007CE24(sp->rootTrans);
        ret = 1;
    }
    return ret;
}
