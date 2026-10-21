#include "ctx.h"
#include "sound.h"

typedef struct Xfer {
    u32 addr;
    u32 size;
    u32 spu;
} Xfer;

extern SndCtl D_800F7680_sndCtl;
extern Xfer D_800E1840_sndDmaQueue[];
extern SndBank D_800E1240_sndBanks[];
extern s16 Snd_StartSpuDma_800A132C(u8, u32, u32, u32);

s16 Snd_OpenBank_800A1B3C(u32 src, SndBankHdr *hdr, u32 spu) {
    SndCtl *ctrl = &D_800F7680_sndCtl;
    u32 size;
    u16 i;
    s16 ret;

    if (src & 3) {
        goto fail;
    }

    if ((u32)hdr & 3) {
        goto fail;
    }

    if (spu > 0x80000) {
        goto fail;
    }

    if (spu & 0xF) {
        goto fail;
    }

    size = hdr->sampleSize;

    if (hdr->magic != 0x64685353) {
        goto fail;
    }

    if (ctrl->dmaBusy != 0) {
        if (++ctrl->dmaQueued <= 0x20) {
            D_800E1840_sndDmaQueue[ctrl->dmaQueued - 1].addr = src;
            D_800E1840_sndDmaQueue[ctrl->dmaQueued - 1].size = size;
            D_800E1840_sndDmaQueue[ctrl->dmaQueued - 1].spu = spu;
        } else {
            ctrl->dmaQueued--;
            goto fail;
        }
    } else if (size != 0) {
        Snd_StartSpuDma_800A132C(0, src, size, spu);
    } else {
        ctrl->dmaBusy = 0;
    }

    for (i = 0; i < 0x7F; i++) {
        if (D_800E1240_sndBanks[i].used == 0) {
            D_800E1240_sndBanks[i].used = 1;
            D_800E1240_sndBanks[i].hdr = hdr;
            D_800E1240_sndBanks[i].spuAddr = spu >> 3;
            break;
        }
    }

    ret = i;
    // shared ret/exit: early returns sign-extend at each return; needed for the byte match
    goto end;
fail:
    ret = -1;
end:
    return ret;
}

s16 func_800A1CE4(SndBankHdr *hdr, u32 spu) {
    SndBank *e;
    s16 i;

    if ((u32)hdr & 3 || spu > 0x80000 || spu & 0xF) {
        goto fail;
    }

    if (hdr->magic == 0x64685353) {
        for (i = 0; i < 0x7F; i++) {
            e = &D_800E1240_sndBanks[i];
            if (e->used == 0) {
                goto found;
            }
        }
    }

    return -1;
found:
    e->used = 1;
    e->hdr = hdr;
    e->spuAddr = spu >> 3;
    return i;
fail:
    return -1;
}
