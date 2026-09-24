#include "ctx.h"

typedef struct {
    u8 pad0[0x1A6];
    u16 unk1A6;
    u16 pad1A8;
    u16 unk1AA;
} SpuRegs;

typedef struct {
    u8 pad0[0x1C];
    s16 unk1C;
} SpuState;

extern SpuRegs *D_8016F3F4;
extern SpuState D_80170F00;
extern u32 *D_8016F3D0;
extern u32 *D_8016F3C0;
extern u32 *D_8016F3C4;
extern u32 *D_8016F3C8;
extern void func_80123490(s32);

s16 func_80126ED8(u8 dir, u32 addr, u32 size, u32 spuAddr) {
    u32 v = 0;
    SpuState *st = &D_80170F00;
    u16 ctl;
    u32 dpcr;
    s32 chcr;
    s16 n;

    if (dir != 0) {
        ctl = 0x70;
        dpcr = 0x22000000;
        chcr = v;
        chcr = v;
    } else {
        ctl = 0x60;
        dpcr = 0x20000000;
        chcr = 1;
    }
    v = D_8016F3F4->unk1AA;
    D_8016F3F4->unk1A6 = spuAddr >> 3;
    st->unk1C = 1;
    v &= 0xFFCF;
    v |= ctl;
    func_80123490(1);
    D_8016F3F4->unk1AA = v;
    func_80123490(1);
    *D_8016F3D0 = (*D_8016F3D0 & 0xF0FFFFFF) | dpcr;
    func_80123490(1);
    *D_8016F3C0 = addr;
    n = size & 0x3F;
    n = (size >> 6) + (n != 0);
    *D_8016F3C4 = (n << 16) | 0x10;
    v = chcr | 0x01000200;
    *D_8016F3C8 = v;
    return n;
}
