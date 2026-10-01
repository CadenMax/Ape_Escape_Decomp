#include "ctx.h"
#include "sound.h"

typedef struct {
    s32 addr;                           // SPU DMA queue entry: addr
    void *size;                         // SPU DMA queue entry: size
    u32 spu;                            // SPU DMA queue entry: spu
} SndXfer;

extern SndCtl D_801806C0_sndCtl;
extern SndXfer D_8017EAC0_sndDmaQueue[];
extern SndBank D_8017E4C0_sndBanks[];
extern void Snd_StartSpuDma_801329F8(s32, s32, s32, u32);

s16 Snd_OpenBank_80133230(s32 src, SndBankHdr *hdr, u32 spu) {
    SndCtl *p;
    s32 size;
    s16 ret;
    u8 i;

    p = &D_801806C0_sndCtl;
    if (src & 3) {
        goto error;
    }
    if ((s32)hdr & 3) {
        goto error;
    }
    if (spu > 0x80000) {
        goto error;
    }
    if (spu & 0xF) {
        goto error;
    }
    size = hdr->sampleSize;
    if (hdr->magic != 0x64685353) {
        goto error;
    }
    if (p->dmaBusy != 0) {
        p->dmaQueued++;
        if (p->dmaQueued <= 0x20) {
            D_8017EAC0_sndDmaQueue[p->dmaQueued - 1].addr = src;
            D_8017EAC0_sndDmaQueue[p->dmaQueued - 1].size = (void *)size;
            D_8017EAC0_sndDmaQueue[p->dmaQueued - 1].spu = spu;
        } else {
            p->dmaQueued--;
            goto error;
        }
    } else if (size != 0) {
        Snd_StartSpuDma_801329F8(0, src, size, spu);
    } else {
        p->dmaBusy = 0;
    }
    for (i = 0; i < 0x7F; i++) {
        if (D_8017E4C0_sndBanks[i].used == 0) {
            D_8017E4C0_sndBanks[i].used = 1;
            D_8017E4C0_sndBanks[i].hdr = hdr;
            D_8017E4C0_sndBanks[i].spuAddr = spu >> 3;
            break;
        }
    }
    ret = i;
    goto end;
error:
    ret = -1;
end:
    return ret;
}
