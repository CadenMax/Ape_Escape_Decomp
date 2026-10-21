#include "ctx.h"
#include "sound.h"

extern SpuRegs *D_800E1934_spuRegs;
extern SndCtl D_800F7680_sndCtl;
extern u32 D_800E1840_sndDmaQueue[][3];
extern void (*D_800B4EAC_sndDmaCallback)(void);
extern void DMACallback(s32, void *);
extern s16 Snd_StartSpuDma_800A132C(u8, u32, u32, u32);

void Snd_SetDmaCallback_800A07BC(void *callback) {
    DMACallback(4, callback);
}

void func_800A07E0(void) {
    SndCtl *ctrl;
    u16 i;
    u16 j;

    D_800E1934_spuRegs->ctrl &= 0xFFCF;
    ctrl = &D_800F7680_sndCtl;
    ctrl->dmaBusy = 0;
    // goto loop, not while: a structured loop lets loop.c hoist the queue address and
    // reorders the prologue; needed for the byte match
loop:
    if (ctrl->dmaQueued != 0) {
        if ((D_800E1840_sndDmaQueue[0][1] & 0x7FFFFFFF) == 0) {
            for (i = 0; i < ctrl->dmaQueued - 1; i++) {
                for (j = 0; j < 3; j++) {
                    D_800E1840_sndDmaQueue[i][j] = D_800E1840_sndDmaQueue[i + 1][j];
                }
            }

            ctrl->dmaQueued--;
            goto loop;
        }

        if ((s32)D_800E1840_sndDmaQueue[0][1] < 0) {
            Snd_StartSpuDma_800A132C(1, D_800E1840_sndDmaQueue[0][0], D_800E1840_sndDmaQueue[0][1] & 0x7FFFFFFF, D_800E1840_sndDmaQueue[0][2]);
        } else {
            Snd_StartSpuDma_800A132C(0, D_800E1840_sndDmaQueue[0][0], D_800E1840_sndDmaQueue[0][1], D_800E1840_sndDmaQueue[0][2]);
        }

        for (i = 0; i < ctrl->dmaQueued - 1; i++) {
            for (j = 0; j < 3; j++) {
                D_800E1840_sndDmaQueue[i][j] = D_800E1840_sndDmaQueue[i + 1][j];
            }
        }

        ctrl->dmaQueued--;
        return;
    }

    if (ctrl->dmaCallbackOn != 0) {
        D_800B4EAC_sndDmaCallback();
    }
}
