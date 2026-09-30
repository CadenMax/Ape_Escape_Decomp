#include "ctx.h"
#include "sound.h"

extern SndCtl D_801806C0;

extern s32 func_80132B44(void);
extern s16 func_80132948(s32, s16);
extern s32 func_80130114(s32, s32, s32);

s16 func_8013497C(u8 arg0, u8 arg1, u8 arg2, s16 arg3, s16 arg4, s16 arg5) {
    SndCtl *p = &D_801806C0;
    u8 id = arg0;

    if (func_80132B44() != 0) {
        return -1;
    }
    if (arg0 & 0x80) {
        id = arg0 & 0x7F;
        p->seReverb = 1;
    }
    p->seVolL = func_80132948(0x1000, arg3);
    p->seVolR = func_80132948(0x1000, arg4);
    p->sePitch = arg5;
    p->sePending = 1;
    return func_80130114(id, arg1, arg2);
}
