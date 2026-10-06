#include "ctx.h"
#include "sound.h"

extern SpuRegs *D_8017EBB4_spuRegs;
extern SndCtl D_801806C0_sndCtl;
extern s16 D_8017DB30_sndVoices[24][51];
// SndBank[0x7F] (sound.h), cleared word by word like Snd_Init_80132B98
extern s32 D_8017E4C0_sndBanks[127][3];

extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern void CloseEvent(s32 arg0);

void Snd_Shutdown_80132EC4(void) {
    s16 i;
    s16 j;
    SndCtl *p;
    SpuRegs *q;

    p = &D_801806C0_sndCtl;
    q = D_8017EBB4_spuRegs;
    *(s32 *)&q->keyOffLo = 0;
    *(s32 *)&q->reverbVolL = 0;
    *(s32 *)&q->mainVolL = 0;
    q->ctrl = 0;
    q->xferCtrl = 0;
    EnterCriticalSection();
    CloseEvent(p->spuEvent);
    ExitCriticalSection();

    for (j = 0; j < 24; j++) {
        for (i = 0; i < 50; i++) {
            D_8017DB30_sndVoices[j][i] = 0;
        }
    }

    for (j = 0; j < 127; j++) {
        for (i = 0; i < 3; i++) {
            D_8017E4C0_sndBanks[j][i] = 0;
        }
    }
}
