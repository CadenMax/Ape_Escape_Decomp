#include "ctx.h"

typedef struct UnkF5B80 {
    u8 pad0[0x24];
    s8 unk24;
    u8 unk25;
    s8 unk26;
    u8 pad27[0x120 - 0x27];
} UnkF5B80;

extern UnkF5B80 D_800F5B80[];

s16 func_800A201C(s16 arg0) {
    UnkF5B80 *p;
    s16 ret;

    p = D_800F5B80;
    p += arg0;
    if (p->unk25 == 0) {
        goto zero;
    }
    ret = -1;
    goto end;
zero:
    p->unk24 = 0;
    p->unk26 = 0;
    ret = 0;
end:
    return ret;
}
