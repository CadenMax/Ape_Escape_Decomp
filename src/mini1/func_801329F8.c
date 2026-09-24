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

extern SpuRegs *D_8017EBB4;
extern SpuState D_801806C0;
extern u32 *D_8017EB90;
extern u32 *D_8017EB80;
extern u32 *D_8017EB84;
extern u32 *D_8017EB88;
extern void func_8012EFB0(s32);

s16 func_801329F8(u8 dir, u32 addr, u32 size, u32 spuAddr) {
    u32 v = 0;
    SpuState *st = &D_801806C0;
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
    v = D_8017EBB4->unk1AA;
    D_8017EBB4->unk1A6 = spuAddr >> 3;
    st->unk1C = 1;
    v &= 0xFFCF;
    v |= ctl;
    func_8012EFB0(1);
    D_8017EBB4->unk1AA = v;
    func_8012EFB0(1);
    *D_8017EB90 = (*D_8017EB90 & 0xF0FFFFFF) | dpcr;
    func_8012EFB0(1);
    *D_8017EB80 = addr;
    n = size & 0x3F;
    n = (size >> 6) + (n != 0);
    *D_8017EB84 = (n << 16) | 0x10;
    v = chcr | 0x01000200;
    *D_8017EB88 = v;
    return n;
}
