#include "ctx.h"

typedef struct Struct8017EBB8 {
    u8 unk00[0x10];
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
    u8 unkDA[0x120 - 0xDA];
} Struct8017EBB8;

extern Struct8017EBB8 D_8017EBB8[];
extern u8 *D_80180708;
extern u8 *D_8018070C;

u8 func_80132574(s16 arg0, u8 arg1, u16 arg2, u8 arg3) {
    Struct8017EBB8 *p;
    u8 ret;

    p = D_8017EBB8;
    p += arg0;
    if (arg2 == 0xFFFF) {
        D_80180708 = p->unk10;
        p->unk8A[0] = 1;
        p->unk9A[0] = arg3;
        p->unkAA[0] = arg1;
        p->unkBA[0] = arg1;
        p->unkCA[0] = D_80180708[0];
        ret = D_80180708[0];
    } else {
        D_8018070C = p->unk10 + (arg2 * 0x10 + 0x10);
        p->unk3A[arg2] = 1;
        p->unk4A[arg2] = arg3;
        p->unk5A[arg2] = arg1;
        p->unk6A[arg2] = arg1;
        p->unk7A[arg2] = D_8018070C[3];
        ret = D_8018070C[3];
    }
    p->unk38 = 1;
    return ret;
}
