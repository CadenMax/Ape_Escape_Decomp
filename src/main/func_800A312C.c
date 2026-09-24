#include "ctx.h"

typedef struct Chan {
    u8 pad0[0x25];
    u8 unk25;
    u8 pad26[0x10];
    u8 unk36;
    u8 pad37;
    u8 unk38;
    u8 pad39[0xAB];
    u8 unkE4;
    u8 padE5[0x1F];
    s16 unk104;
    u8 pad106[0x1A];
} Chan;

typedef struct SndCtrl {
    u8 pad0[0x26];
    u8 unk26;
    u8 unk27;
} SndCtrl;

extern Chan D_800F5B80[];
extern SndCtrl D_800F7680;

s16 func_800A312C(s16 ch) {
    Chan *p;
    SndCtrl *ctrl;
    s16 r;
    s32 t;
    s16 u;

    p = D_800F5B80;
    p = &p[ch];
    r = p->unk25;
    u = r;
    u |= p->unkE4 << 1;
    r = u;
    ctrl = &D_800F7680;
    if (p->unk38) {
        t = u;
        if (p->unk36 == 0) {
            t |= 4;
        }
        r = t | (p->unk36 << 3);
    }
    return r | (ctrl->unk26 << 4) | (ctrl->unk27 << 5);
}
