#include "ctx.h"

typedef struct Unk8016F3F8 {
    u8 unk0[0x10];
    u8 *unk10;
    u8 unk14[0x24];
    u8 unk38;
    u8 unk39;
    u8 unk3A[0x10];
    u8 unk4A[0x10];
    u8 unk5A[0x10];
    u8 unk6A[0x10];
    u8 unk7A[0x10];
    u8 unk8A[0x10];
    u8 unk9A[0x10];
    u8 unkAA[0x10];
    u8 unkBA[0x10];
    u8 unkCA[0x10];
    u8 unkDA[0x46];
} Unk8016F3F8;

extern Unk8016F3F8 D_8016F3F8[];
extern u8 *D_80170F48;
extern u8 *D_80170F4C;

s16 func_80126A54(s16 arg0, s16 arg1, u16 arg2, s16 arg3) {
    Unk8016F3F8 *p;
    u8 ret;

    p = D_8016F3F8;
    p = &p[arg0];
    if (arg2 == 0xFFFF) {
        D_80170F48 = p->unk10;
        p->unk8A[0] = 1;
        p->unk9A[0] = arg3;
        p->unkAA[0] = arg1;
        p->unkBA[0] = arg1;
        p->unkCA[0] = D_80170F48[0];
        ret = D_80170F48[0];
    } else {
        D_80170F4C = p->unk10 + (arg2 * 0x10 + 0x10);
        p->unk3A[arg2] = 1;
        p->unk4A[arg2] = arg3;
        p->unk5A[arg2] = arg1;
        p->unk6A[arg2] = arg1;
        p->unk7A[arg2] = D_80170F4C[3];
        ret = D_80170F4C[3];
    }
    p->unk38 = 1;
    return ret;
}
