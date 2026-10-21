#include "ctx.h"
#include "sound.h"

typedef struct {
    u32 addr;                           // RAM source of the sample data
    u32 size;                           // bytes (SndBankHdr.sampleSize)
    u32 spu;                            // SPU destination address
} Unk8016F300;

extern SndBank D_8016ED00_sndBanks[];
extern Unk8016F300 D_8016F300_sndDmaQueue[];
extern SndCtl D_80170F00_sndCtl;
extern void Snd_StartSpuDma_80126ED8(s32, u32, u32, u32);

s16 Snd_OpenBank_80127710(u32 src, SndBankHdr *hdr, u32 spuAddr) {
    SndCtl *p = &D_80170F00_sndCtl;
    u32 sampleSize;
    s32 i;
    s32 ret;

    if (!(src & 3) && !((u32)hdr & 3) && spuAddr <= 0x80000 && !(spuAddr & 0xF)) {
        sampleSize = hdr->sampleSize;

        if (hdr->magic == 0x64685353) {
            if (p->dmaBusy != 0) {
                if (++p->dmaQueued <= 0x20) {
                    D_8016F300_sndDmaQueue[p->dmaQueued - 1].addr = src;
                    D_8016F300_sndDmaQueue[p->dmaQueued - 1].size = sampleSize;
                    D_8016F300_sndDmaQueue[p->dmaQueued - 1].spu = spuAddr;
                } else {
                    p->dmaQueued--;
                    ret = -1;
                    goto end;
                }
            } else if (sampleSize != 0) {
                Snd_StartSpuDma_80126ED8(0, src, sampleSize, spuAddr);
            } else {
                p->dmaBusy = 0;
            }

            for (i = 0; (u8)i < 0x7F; i++) {
                if (D_8016ED00_sndBanks[(u8)i].used == 0) {
                    D_8016ED00_sndBanks[(u8)i].used = 1;
                    D_8016ED00_sndBanks[(u8)i].hdr = hdr;
                    D_8016ED00_sndBanks[(u8)i].spuAddr = spuAddr >> 3;
                    break;
                }
            }

            ret = i & 0xFF;
        } else {
            ret = -1;
        }
    } else {
        ret = -1;
    }
end:
    return ret;
}
