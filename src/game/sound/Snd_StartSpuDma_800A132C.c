#include "ctx.h"
#include "sound.h"

extern SpuRegs *D_800E1934_spuRegs;
extern SndCtl D_800F7680_sndCtl;
extern u32 *D_800E1910_spuDelayReg;
extern u32 *D_800E1900_spuDmaMadr;
extern u32 *D_800E1904_spuDmaBcr;
extern u32 *D_800E1908_spuDmaChcr;
extern void Snd_SpinDelay_8009D87C(s32);

s16 Snd_StartSpuDma_800A132C(u8 dir, u32 addr, u32 size, u32 spuAddr) {
    u32 v = 0;
    SndCtl *st = &D_800F7680_sndCtl;
    u16 ctl;
    u32 dpcr;
    s32 chcr;
    s16 n;

    if (dir != 0) {
        ctl = 0x70;
        dpcr = 0x22000000;
        // the repeated copy keeps v's 0 in a saved register (chcr copies it rather
        // than loading 0); needed for the byte match
        chcr = v;
        chcr = v;
    } else {
        ctl = 0x60;
        dpcr = 0x20000000;
        chcr = 1;
    }

    v = D_800E1934_spuRegs->ctrl;
    D_800E1934_spuRegs->xferAddr = spuAddr >> 3;
    st->dmaBusy = 1;
    v &= 0xFFCF;
    v |= ctl;
    Snd_SpinDelay_8009D87C(1);
    D_800E1934_spuRegs->ctrl = v;
    Snd_SpinDelay_8009D87C(1);
    *D_800E1910_spuDelayReg = (*D_800E1910_spuDelayReg & 0xF0FFFFFF) | dpcr;
    Snd_SpinDelay_8009D87C(1);
    *D_800E1900_spuDmaMadr = addr;
    n = size & 0x3F;
    n = (size >> 6) + (n != 0);
    *D_800E1904_spuDmaBcr = (n << 16) | 0x10;
    v = chcr | 0x01000200;
    *D_800E1908_spuDmaChcr = v;
    return n;
}
