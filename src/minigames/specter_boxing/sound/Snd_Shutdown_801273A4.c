#include "ctx.h"
#include "sound.h"

extern SpuRegs *D_8016F3F4_spuRegs;
extern SndCtl D_80170F00_sndCtl;
extern s16 D_8016E370_sndVoices[24][51];
// SndBank[0x7F] (sound.h), cleared word by word like Snd_Init_80127078
extern s32 D_8016ED00_sndBanks[127][3];

extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern void CloseEvent(s32);

void Snd_Shutdown_801273A4(void) {
    SndCtl *p = &D_80170F00_sndCtl;
    s16 i;
    s16 j;

    *(s32 *)&D_8016F3F4_spuRegs->keyOffLo = 0;
    *(s32 *)&D_8016F3F4_spuRegs->reverbVolL = 0;
    *(s32 *)&D_8016F3F4_spuRegs->mainVolL = 0;
    D_8016F3F4_spuRegs->ctrl = 0;
    D_8016F3F4_spuRegs->xferCtrl = 0;
    EnterCriticalSection();
    CloseEvent(p->spuEvent);
    ExitCriticalSection();

    for (j = 0; j < 0x18; j++) {
        for (i = 0; i < 0x32; i++) {
            D_8016E370_sndVoices[j][i] = 0;
        }
    }

    for (j = 0; j < 0x7F; j++) {
        for (i = 0; i < 3; i++) {
            D_8016ED00_sndBanks[j][i] = 0;
        }
    }
}
