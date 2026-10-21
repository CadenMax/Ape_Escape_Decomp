#include "ctx.h"
#include "sound.h"

typedef struct Xfer {
    u32 addr;
    u32 size;
    u32 spu;
} Xfer;

extern SndCtl D_801806C0_sndCtl;
extern Xfer D_8017EAC0_sndDmaQueue[];
extern s16 Snd_StartSpuDma_801329F8(u8, u32, u32, u32);

s16 Snd_QueueSpuWrite_80133004(u32 src, u32 spu, u32 size) {
    SndCtl *ctrl = &D_801806C0_sndCtl;
    s16 ret;

    if (spu > 0x80000 || size > 0x80000 || (src & 3)) {
        goto fail;
    }

    if (ctrl->dmaBusy != 0) {
        if (++ctrl->dmaQueued <= 0x20) {
            D_8017EAC0_sndDmaQueue[ctrl->dmaQueued - 1].addr = src;
            D_8017EAC0_sndDmaQueue[ctrl->dmaQueued - 1].size = size;
            D_8017EAC0_sndDmaQueue[ctrl->dmaQueued - 1].spu = spu;
            ret = 0;
            goto end;
        }

        ctrl->dmaQueued--;
        goto fail;
    }

    Snd_StartSpuDma_801329F8(0, src, size, spu);
    ret = 1;
    goto end;
fail:
    ret = -1;
end:
    return ret;
}

s16 func_80133100(u32 spu, u32 dst, u32 size) {
    SndCtl *ctrl = &D_801806C0_sndCtl;
    s16 ret;

    if (spu > 0x80000 || size > 0x80000) {
        goto fail;
    }

    if (ctrl->dmaBusy != 0) {
        if (++ctrl->dmaQueued <= 0x20) {
            D_8017EAC0_sndDmaQueue[ctrl->dmaQueued - 1].addr = dst;
            D_8017EAC0_sndDmaQueue[ctrl->dmaQueued - 1].size = size | 0x80000000;
            D_8017EAC0_sndDmaQueue[ctrl->dmaQueued - 1].spu = spu;
            ret = 0;
            goto end;
        }

        ctrl->dmaQueued--;
        goto fail;
    }

    Snd_StartSpuDma_801329F8(1, dst, size, spu);
    ret = 1;
    goto end;
fail:
    ret = -1;
end:
    return ret;
}

