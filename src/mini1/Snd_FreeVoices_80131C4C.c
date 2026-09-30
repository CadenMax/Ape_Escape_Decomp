#include "ctx.h"
#include "sound.h"

typedef struct {
    u16 v[8];
} SpuVoice;

typedef struct {
    SpuVoice voice[24];
} SpuRegs;

extern SndCtl D_801806C0_sndCtl;
extern SndSeq D_8017EBB8_sndSeqs[];
extern u16 D_8017DB30_sndVoices[24][0x33];
extern SpuRegs *D_8017EBB4_spuRegs;

void Snd_FreeVoices_80131C4C(void) {
    SndCtl *ctl;
    SndSeq *p;
    u16 i;
    u16 j;
    u8 tmp;
    u16 val;

    ctl = &D_801806C0_sndCtl;
    p = D_8017EBB8_sndSeqs;
    for (i = 0; i < 24; i++) {
        tmp = p->seDone;
        if (tmp == 1 && p->seActive == tmp) {
            for (j = 0; j < 24; j++) {
                if (D_8017DB30_sndVoices[j][3] == i) {
                    goto next;
                }
            }
            p->wait = 0;
            p->seActive = 0;
            p->sePlaying = 0;
            p->seDone = 0;
            p->volScaleR = 0;
            p->volScaleL = 0;
            p->pitchScaleOn = 0;
            p->volScaleOn = 0;
            p->bank = 0;
            ctl->sePending = 0;
        }
    next:
        p++;
    }

    for (i = 0; i < 24; i++) {
        if ((D_8017EBB4_spuRegs->voice[i].v[6] & 0x7FFF) < 0x10 && D_8017DB30_sndVoices[i][4] == 1) {
            if (D_8017DB30_sndVoices[i][13] != 0) {
                ctl->seVoices -= (ctl->seVoices != 0);
            }
            for (j = 0; j < 24; j++) {
                val = D_8017DB30_sndVoices[j][5];
                if (D_8017DB30_sndVoices[i][5] < val && val != 0xFFFF) {
                    D_8017DB30_sndVoices[j][5] = val - 1;
                }
            }
            for (j = 0; j < 0x33; j++) {
                D_8017DB30_sndVoices[i][j] = 0;
            }
            D_8017DB30_sndVoices[i][3] = 0xFFFF;
            D_8017DB30_sndVoices[i][19] = 0xFFFF;
            D_8017DB30_sndVoices[i][18] = 0xFFFF;
            D_8017DB30_sndVoices[i][17] = 0xFFFF;
            D_8017DB30_sndVoices[i][5] = 0xFFFF;
            D_8017DB30_sndVoices[i][39] = 0x78;
            ctl->voices -= (ctl->voices != 0);
        }
    }
}
