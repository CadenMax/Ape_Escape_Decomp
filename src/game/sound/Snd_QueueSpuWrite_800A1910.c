#include "ctx.h"
#include "sound.h"

typedef struct Xfer {
    u32 addr;
    u32 size;
    u32 spu;
} Xfer;

extern SndCtl D_800F7680_sndCtl;
extern Xfer D_800E1840_sndDmaQueue[];
extern s16 Snd_StartSpuDma_800A132C(u8, u32, u32, u32);

s16 Snd_QueueSpuWrite_800A1910(u32 src, u32 spu, u32 size) {
    SndCtl *ctrl = &D_800F7680_sndCtl;
    s16 ret;

    if (spu > 0x80000 || size > 0x80000 || (src & 3)) {
        goto fail;
    }

    if (ctrl->dmaBusy != 0) {
        if (++ctrl->dmaQueued <= 0x20) {
            D_800E1840_sndDmaQueue[ctrl->dmaQueued - 1].addr = src;
            D_800E1840_sndDmaQueue[ctrl->dmaQueued - 1].size = size;
            D_800E1840_sndDmaQueue[ctrl->dmaQueued - 1].spu = spu;
            ret = 0;
            goto end;
        }

        ctrl->dmaQueued--;
        goto fail;
    }

    Snd_StartSpuDma_800A132C(0, src, size, spu);
    ret = 1;
    goto end;
fail:
    ret = -1;
end:
    return ret;
}

s16 func_800A1A0C(u32 spu, u32 dst, u32 size) {
    SndCtl *ctrl = &D_800F7680_sndCtl;
    s16 ret;

    if (spu > 0x80000 || size > 0x80000) {
        goto fail;
    }

    if (ctrl->dmaBusy != 0) {
        if (++ctrl->dmaQueued <= 0x20) {
            D_800E1840_sndDmaQueue[ctrl->dmaQueued - 1].addr = dst;
            D_800E1840_sndDmaQueue[ctrl->dmaQueued - 1].size = size | 0x80000000;
            D_800E1840_sndDmaQueue[ctrl->dmaQueued - 1].spu = spu;
            ret = 0;
            goto end;
        }

        ctrl->dmaQueued--;
        goto fail;
    }

    Snd_StartSpuDma_800A132C(1, dst, size, spu);
    ret = 1;
    goto end;
fail:
    ret = -1;
end:
    return ret;
}
