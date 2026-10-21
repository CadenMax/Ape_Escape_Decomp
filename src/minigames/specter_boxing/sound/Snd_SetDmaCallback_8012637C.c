#include "ctx.h"
#include "sound.h"

extern SpuRegs *D_8016F3F4_spuRegs;
extern SndCtl D_80170F00_sndCtl;
extern u32 D_8016F300_sndDmaQueue[][3];
extern void (*D_80170EF8_sndDmaCallback)(void);
extern void DMACallback(s32, void *);
extern s16 Snd_StartSpuDma_80126ED8(u8, u32, u32, u32);

void Snd_SetDmaCallback_8012637C(void *callback) {
    DMACallback(4, callback);
}

void func_801263A0(void) {
    SndCtl *ctrl;
    u8 i;
    u8 j;

    D_8016F3F4_spuRegs->ctrl &= 0xFFCF;
    ctrl = &D_80170F00_sndCtl;
    ctrl->dmaBusy = 0;
    // goto loop, not while/continue: a real loop goes through loop.c and compiles
    // differently -- needed for the byte match
loop:
    if (ctrl->dmaQueued != 0) {
        if ((D_8016F300_sndDmaQueue[0][1] & 0x7FFFFFFF) == 0) {
            for (i = 0; i < ctrl->dmaQueued - 1; i++) {
                for (j = 0; j < 3; j++) {
                    D_8016F300_sndDmaQueue[i][j] = D_8016F300_sndDmaQueue[i + 1][j];
                }
            }

            ctrl->dmaQueued--;
            goto loop;
        }

        if ((s32)D_8016F300_sndDmaQueue[0][1] < 0) {
            Snd_StartSpuDma_80126ED8(1, D_8016F300_sndDmaQueue[0][0], D_8016F300_sndDmaQueue[0][1] & 0x7FFFFFFF, D_8016F300_sndDmaQueue[0][2]);
        } else {
            Snd_StartSpuDma_80126ED8(0, D_8016F300_sndDmaQueue[0][0], D_8016F300_sndDmaQueue[0][1], D_8016F300_sndDmaQueue[0][2]);
        }

        for (i = 0; i < ctrl->dmaQueued - 1; i++) {
            for (j = 0; j < 3; j++) {
                D_8016F300_sndDmaQueue[i][j] = D_8016F300_sndDmaQueue[i + 1][j];
            }
        }

        ctrl->dmaQueued--;
        return;
    }

    if (ctrl->dmaCallbackOn != 0) {
        D_80170EF8_sndDmaCallback();
    }
}
