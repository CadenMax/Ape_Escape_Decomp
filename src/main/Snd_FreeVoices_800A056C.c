#include "ctx.h"
#include "sound.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u8 padE[2];
} Unk8016F3F4;

extern SndSeq D_800F5B80_sndSeqs[];
extern u16 D_800E08B0_sndVoices[][51];
extern Unk8016F3F4 *D_800E1934_spuRegs;
extern SndCtl D_800F7680_sndCtl;

void Snd_FreeVoices_800A056C(void) {
    SndCtl *g;
    Unk8016F3F4 *e;
    SndSeq *p;
    u16 i;
    u16 j;

    g = &D_800F7680_sndCtl;
    p = D_800F5B80_sndSeqs;
    for (i = 0; i < 0x18; i++, p++) {
        if (p->seDone == 1) {
            if (p->seActive == p->seDone) {
                for (j = 0; j < 0x18; j++) {
                    if (D_800E08B0_sndVoices[j][3] == i) {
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
                p->seActive = 0;
                g->sePending = 0;
            }
        }
    next:
        ;
    }

    for (i = 0; i < 0x18; i++) {
        e = D_800E1934_spuRegs + i;
        if ((e->unkC & 0x7FFF) < 0x10) {
            if (D_800E08B0_sndVoices[i][4] == 1) {
                if (D_800E08B0_sndVoices[i][0xD] != 0) {
                    g->seVoices -= (g->seVoices != 0);
                }
                for (j = 0; j < 0x18; j++) {
                    if ((D_800E08B0_sndVoices[i][5] < D_800E08B0_sndVoices[j][5]) && (D_800E08B0_sndVoices[j][5] != 0xFFFF)) {
                        D_800E08B0_sndVoices[j][5] = D_800E08B0_sndVoices[j][5] - 1;
                    }
                }
                for (j = 0; j < 0x33; j++) {
                    D_800E08B0_sndVoices[i][j] = 0;
                }
                D_800E08B0_sndVoices[i][3] = 0xFFFF;
                D_800E08B0_sndVoices[i][0x13] = 0xFFFF;
                D_800E08B0_sndVoices[i][0x12] = 0xFFFF;
                D_800E08B0_sndVoices[i][0x11] = 0xFFFF;
                D_800E08B0_sndVoices[i][5] = 0xFFFF;
                D_800E08B0_sndVoices[i][0x27] = 0x78;
                g->voices -= (g->voices != 0);
            }
        }
    }
}
