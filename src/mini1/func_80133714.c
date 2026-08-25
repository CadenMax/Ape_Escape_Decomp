#include "ctx.h"

typedef struct Unk8017EBB8 {
    u8 unk00[0x24];
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 unk27[0xF9];
} Unk8017EBB8;

extern Unk8017EBB8 D_8017EBB8[];

s16 func_80133714(s16 arg0) {
    Unk8017EBB8 *p;
    s16 ret;

    p = D_8017EBB8;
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
