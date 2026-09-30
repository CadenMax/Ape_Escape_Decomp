#include "ctx.h"
#include "sound.h"

typedef struct Xfer {
    u32 addr;
    u32 size;
    u32 spu;
} Xfer;

typedef struct Bank {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
} Bank;

typedef struct E1240 {
    s32 unk0;
    Bank *unk4;
    u32 unk8;
} E1240;

extern SndCtl D_800F7680_sndCtl;
extern Xfer D_800E1840_sndDmaQueue[];
extern E1240 D_800E1240_sndBanks[];
extern s16 Snd_StartSpuDma_800A132C(u8, u32, u32, u32);

s16 Snd_OpenBank_800A1B3C(u32 src, Bank *hdr, u32 spu) {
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
    size = hdr->unk4;
    if (hdr->unkC != 0x64685353) {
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
        if (D_800E1240_sndBanks[i].unk0 == 0) {
            D_800E1240_sndBanks[i].unk0 = 1;
            D_800E1240_sndBanks[i].unk4 = hdr;
            D_800E1240_sndBanks[i].unk8 = spu >> 3;
            break;
        }
    }
    ret = i;
    goto end;
fail:
    ret = -1;
end:
    return ret;
}

s16 func_800A1CE4(Bank *hdr, u32 spu) {
    E1240 *e;
    s16 i;

    if ((u32)hdr & 3 || spu > 0x80000 || spu & 0xF) {
        goto fail;
    }
    if (hdr->unkC == 0x64685353) {
        for (i = 0; i < 0x7F; i++) {
            e = &D_800E1240_sndBanks[i];
            if (e->unk0 == 0) {
                goto found;
            }
        }
    }
    return -1;
found:
    e->unk0 = 1;
    e->unk4 = hdr;
    e->unk8 = spu >> 3;
    return i;
fail:
    return -1;
}
