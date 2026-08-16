#include "ctx.h"

typedef struct Struct800F5B80 {
    u8 pad0[0x10];
    u8 *unk10;
    u8 pad14[0x24];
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
    u8 padDA[0x46];
} Struct800F5B80;

extern Struct800F5B80 D_800F5B80[];
extern u8 *D_800B4EA0;
extern u8 *D_800B4EA4;

s16 func_800A0E90(s16 arg0, s16 arg1, u16 arg2, s16 arg3) {
    Struct800F5B80 *p;
    u8 ret;

    p = D_800F5B80;
    p = &p[arg0];
    if (arg2 == 0xFFFF) {
        D_800B4EA4 = p->unk10;
        p->unk8A[0] = 1;
        p->unk9A[0] = arg3;
        p->unkAA[0] = arg1;
        p->unkBA[0] = arg1;
        p->unkCA[0] = D_800B4EA4[0];
        ret = D_800B4EA4[0];
    } else {
        D_800B4EA0 = p->unk10 + (arg2 * 0x10 + 0x10);
        p->unk3A[arg2] = 1;
        p->unk4A[arg2] = arg3;
        p->unk5A[arg2] = arg1;
        p->unk6A[arg2] = arg1;
        p->unk7A[arg2] = D_800B4EA0[3];
        ret = D_800B4EA0[3];
    }
    p->unk38 = 1;
    return ret;
}
