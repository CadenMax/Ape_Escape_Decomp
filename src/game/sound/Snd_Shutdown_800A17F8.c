#include "ctx.h"
#include "sound.h"

extern SpuRegs *D_800E1934_spuRegs;
extern SndCtl D_800F7680_sndCtl;
extern s16 D_800E08B0_sndVoices[24][51];
// SndBank[0x7F] (sound.h), cleared word by word like Snd_Init_800A14CC
extern s32 D_800E1240_sndBanks[127][3];

extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern void CloseEvent(s32);

void Snd_Shutdown_800A17F8(void) {
    SndCtl *p;
    u16 i;
    u16 j;

    p = &D_800F7680_sndCtl;
    *(s32 *)&D_800E1934_spuRegs->keyOffLo = 0;
    *(s32 *)&D_800E1934_spuRegs->reverbVolL = 0;
    *(s32 *)&D_800E1934_spuRegs->mainVolL = 0;
    D_800E1934_spuRegs->ctrl = 0;
    D_800E1934_spuRegs->xferCtrl = 0;
    EnterCriticalSection();
    CloseEvent(p->spuEvent);
    ExitCriticalSection();

    for (i = 0; i < 24; i++) {
        for (j = 0; j < 50; j++) {
            D_800E08B0_sndVoices[i][j] = 0;
        }
    }

    for (i = 0; i < 127; i++) {
        for (j = 0; j < 3; j++) {
            D_800E1240_sndBanks[i][j] = 0;
        }
    }
}
