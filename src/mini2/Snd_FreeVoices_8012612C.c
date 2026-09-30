#include "ctx.h"
#include "sound.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u8 padE[2];
} Unk8016F3F4;

extern SndSeq D_8016F3F8_sndSeqs[];
extern u16 D_8016E370_sndVoices[][51];
extern Unk8016F3F4 *D_8016F3F4_spuRegs;
extern SndCtl D_80170F00_sndCtl;

void Snd_FreeVoices_8012612C(void) {
    SndCtl *g;
    Unk8016F3F4 *e;
    SndSeq *p;
    u16 i;
    u16 j;

    g = &D_80170F00_sndCtl;
    p = D_8016F3F8_sndSeqs;
    for (i = 0; i < 0x18; i++, p++) {
        if (p->seDone == 1) {
            if (p->seActive == p->seDone) {
                for (j = 0; j < 0x18; j++) {
                    if (D_8016E370_sndVoices[j][3] == i) {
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
                g->sePending = 0;
            }
        }
    next:
        ;
    }

    for (i = 0; i < 0x18; i++) {
        e = D_8016F3F4_spuRegs + i;
        if ((e->unkC & 0x7FFF) < 0x10) {
            if (D_8016E370_sndVoices[i][4] == 1) {
                if (D_8016E370_sndVoices[i][0xD] != 0) {
                    g->seVoices -= (g->seVoices != 0);
                }
                for (j = 0; j < 0x18; j++) {
                    if ((D_8016E370_sndVoices[i][5] < D_8016E370_sndVoices[j][5]) && (D_8016E370_sndVoices[j][5] != 0xFFFF)) {
                        D_8016E370_sndVoices[j][5] = D_8016E370_sndVoices[j][5] - 1;
                    }
                }
                for (j = 0; j < 0x33; j++) {
                    D_8016E370_sndVoices[i][j] = 0;
                }
                D_8016E370_sndVoices[i][3] = 0xFFFF;
                D_8016E370_sndVoices[i][0x13] = 0xFFFF;
                D_8016E370_sndVoices[i][0x12] = 0xFFFF;
                D_8016E370_sndVoices[i][0x11] = 0xFFFF;
                D_8016E370_sndVoices[i][5] = 0xFFFF;
                D_8016E370_sndVoices[i][0x27] = 0x78;
                g->voices -= (g->voices != 0);
            }
        }
    }
}
