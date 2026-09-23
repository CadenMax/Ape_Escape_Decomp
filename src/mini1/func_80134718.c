#include "ctx.h"

typedef struct Struct800F5B80 {
    u8 unk0[0x24];
    u8 unk24;
    u8 unk25;
    u8 pad26[0x36 - 0x26];
    u8 unk36;
    u8 pad37;
    u8 unk38;
    u8 pad39[0xE4 - 0x39];
    u8 unkE4;
    u8 padE5[0x104 - 0xE5];
    s16 unk104;
    u8 pad106[0x120 - 0x106];
} Struct800F5B80;

typedef struct {
    u8 pad0[0x26];
    u8 unk26;
    u8 unk27;
} Snd;

extern Struct800F5B80 D_8017EBB8[];
extern Snd D_801806C0;
extern s16 func_80132574(s16, s16, u16, s16);

s16 func_80134718(s16 arg0, s16 arg1, s16 arg2) {
    Struct800F5B80 *p;
    s16 ret;

    p = D_8017EBB8;
    p = &p[arg0];
    if (arg1 < 0x100) {
        if (arg2 < 0x80) {
            if (p->unk25 == 0) {
                ret = -1;
                goto done;
            }
            if (arg2 == 0) {
                p->unk36 = 1;
            }
            ret = func_80132574(arg0, arg1, 0xFFFF, arg2);
            goto done;
        }
    }
    ret = -1;
done:
    return ret;
}
