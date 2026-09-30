#include "ctx.h"
#include "sound.h"

typedef struct {
    s32 unk0;
    void *unk4;
    u32 unk8;
} Unk8016ED00;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
} Unk8016F300;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
} FileHeader;

extern Unk8016ED00 D_8016ED00_sndBanks[];
extern Unk8016F300 D_8016F300_sndDmaQueue[];
extern SndCtl D_80170F00_sndCtl;
extern void Snd_StartSpuDma_80126ED8(s32, u32, u32, u32);

s16 Snd_OpenBank_80127710(u32 spuAddr, FileHeader *hdr, u32 size) {
    SndCtl *p = &D_80170F00_sndCtl;
    u32 sector;
    s32 i;
    s32 ret;

    if (!(spuAddr & 3) && !((u32)hdr & 3) && size <= 0x80000 && !(size & 0xF)) {
        sector = hdr->unk4;
        if (hdr->unkC == 0x64685353) {
            if (p->dmaBusy != 0) {
                if (++p->dmaQueued <= 0x20) {
                    D_8016F300_sndDmaQueue[p->dmaQueued - 1].unk0 = spuAddr;
                    D_8016F300_sndDmaQueue[p->dmaQueued - 1].unk4 = sector;
                    D_8016F300_sndDmaQueue[p->dmaQueued - 1].unk8 = size;
                } else {
                    p->dmaQueued--;
                    ret = -1;
                    goto end;
                }
            } else if (sector != 0) {
                Snd_StartSpuDma_80126ED8(0, spuAddr, sector, size);
            } else {
                p->dmaBusy = 0;
            }

            for (i = 0; (u8)i < 0x7F; i++) {
                if (D_8016ED00_sndBanks[(u8)i].unk0 == 0) {
                    D_8016ED00_sndBanks[(u8)i].unk0 = 1;
                    D_8016ED00_sndBanks[(u8)i].unk4 = hdr;
                    D_8016ED00_sndBanks[(u8)i].unk8 = size >> 3;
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
