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
extern s16 func_800A0E90(s16, s16, u16, s16);

s16 func_800A3034(s16 ch, s16 note, s16 vel) {
    Chan *p;
    s16 ret;

    p = D_800F5B80;
    p = &p[ch];
    if (note >= 0x100) {
        goto fail;
    }
    if (vel >= 0x80) {
        goto fail;
    }
    if (p->unk25 == 0) {
        goto fail;
    }
    if (vel == 0) {
        p->unk36 = 1;
    }
    ret = func_800A0E90(ch, note, 0xFFFF, vel);
    goto end;
fail:
    ret = -1;
end:
    return ret;
}

