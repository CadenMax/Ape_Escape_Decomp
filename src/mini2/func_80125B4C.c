#include "ctx.h"

typedef struct Struct8016F3F8 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad4[8];
    s32 unkC;
    u8 pad10[0x109];
    u8 unk119;
    u8 unk11A;
    u8 unk11B;
    u8 pad11C[4];
} Struct8016F3F8;

extern Struct8016F3F8 D_8016F3F8[];

void func_80125B4C(u8 arg0) {
    Struct8016F3F8 *p;
    s32 mode;

    p = D_8016F3F8;
    p = &p[arg0];
    mode = p->unk11A;
    if (mode == 1) {
        goto case12;
    }
    if (mode < 2) {
        if (mode == 0) {
            goto case0;
        }
        goto end;
    }
    if (mode == 2) {
        goto case12;
    }
    goto end;
case0:
    p->unk11B = 0;
    p->unk119 = p->unk3;
    goto end;
case12:
    p->unk11B = p->unk3;
end:
    p->unkC = p->unkC + 3;
}
