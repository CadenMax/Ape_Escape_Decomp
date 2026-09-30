#include "ctx.h"
#include "sound.h"

typedef struct {
    s32 unk0;
    void *unk4;
    u32 unk8;
} UnkEntry;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} UnkHeader;

extern SndCtl D_801806C0_sndCtl;
extern UnkEntry D_8017EAC0_sndDmaQueue[];
extern UnkEntry D_8017E4C0_sndBanks[];
extern void Snd_StartSpuDma_801329F8(s32, s32, s32, u32);

s16 Snd_OpenBank_80133230(s32 src, UnkHeader *hdr, u32 spu) {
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
    size = hdr->unk4;
    if (hdr->unkC != 0x64685353) {
        goto error;
    }
    if (p->dmaBusy != 0) {
        p->dmaQueued++;
        if (p->dmaQueued <= 0x20) {
            D_8017EAC0_sndDmaQueue[p->dmaQueued - 1].unk0 = src;
            D_8017EAC0_sndDmaQueue[p->dmaQueued - 1].unk4 = (void *)size;
            D_8017EAC0_sndDmaQueue[p->dmaQueued - 1].unk8 = spu;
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
        if (D_8017E4C0_sndBanks[i].unk0 == 0) {
            D_8017E4C0_sndBanks[i].unk0 = 1;
            D_8017E4C0_sndBanks[i].unk4 = hdr;
            D_8017E4C0_sndBanks[i].unk8 = spu >> 3;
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
