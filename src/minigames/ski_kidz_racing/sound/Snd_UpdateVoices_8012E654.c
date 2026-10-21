#include "ctx.h"
#include "sound.h"

extern SndSeq D_8017EBB8_sndSeqs[];
extern SndVoice D_8017DB30_sndVoices[];
extern SndCtl D_801806C0_sndCtl;
extern SpuRegs *D_8017EBB4_spuRegs;
extern u16 *D_8017EBA4_sndVibWaveIndex;
extern u8 *D_8017EBA8_sndVibWaveData;
extern u8 D_8013FF00_panTable[][2];

extern s16 Snd_CalcPitch_8012FD68(s32, s32, s32, s32, s32);
extern s16 Snd_VoiceSpuVolume_80132224(u8, u16);
extern s16 Snd_ApplyVolScale_801329A8(u16, s32);
extern s16 Snd_MaxVolume_80132920(s16, s16);
extern u8 Snd_LerpU8_801322CC(u8, u8, u8, u8);

void Snd_UpdateVoices_8012E654(void) {
    SndSeq *p;
    SndCtl *c;
    u8 h;
    SpuVoiceRegs *tp;
    SpuVoiceRegs *tq;
    s16 res;
    s16 i;
    u8 note;
    s8 fine;
    u8 root;
    u8 bend;
    u8 bendRange;
    u8 t;
    s32 v;
    s32 q;
    s32 w;
    s32 fa;
    s32 fb;
    s32 d;
    s32 n;
    s16 scale;
    s16 l;
    s16 r;

    p = D_8017EBB8_sndSeqs;
    c = &D_801806C0_sndCtl;

    for (i = 0; i < 0x18; i++) {
        if (D_8017DB30_sndVoices[i].active != 1) {
            continue;
        }

        p += D_8017DB30_sndVoices[i].seq;
        if (D_8017DB30_sndVoices[i].vibOn == 1 || D_8017DB30_sndVoices[i].portaOn == 1 || p->pitchScaleOn == 1) {
            fine = D_8017DB30_sndVoices[i].fine;
            note = D_8017DB30_sndVoices[i].note;
            root = D_8017DB30_sndVoices[i].root;
            bend = D_8017DB30_sndVoices[i].bend;
            bendRange = D_8017DB30_sndVoices[i].bendRange;

            if (D_8017DB30_sndVoices[i].vibOn == 1 || D_8017DB30_sndVoices[i].portaOn == 1) {
                if (root <= note) {
                    root = 0x78 - (note - root);
                } else {
                    root = root - note + 0x78;
                }

                if (D_8017DB30_sndVoices[i].vibOn != 0) {
                    if (c->rate == 0x3C) {
                        if (D_8017DB30_sndVoices[i].vibRate & 0xF000) {
                            h = (D_8017DB30_sndVoices[i].vibRate >> 12) - 1; D_8017DB30_sndVoices[i].vibRate = (D_8017DB30_sndVoices[i].vibRate & 0xFFF) | (h << 12);
                            D_8017DB30_sndVoices[i].vibPhase += D_8017DB30_sndVoices[i].vibRate & 0xFFF;
                        } else {
                            D_8017DB30_sndVoices[i].vibRate |= 0x6000;
                        }
                    } else {
                        D_8017DB30_sndVoices[i].vibPhase += D_8017DB30_sndVoices[i].vibRate & 0xFFF;
                    }

                    if (D_8017DB30_sndVoices[i].vibPhase >= 0xF0) {
                        D_8017DB30_sndVoices[i].vibPhase = (D_8017DB30_sndVoices[i].vibRate & 0xFFF) >> 1;
                    }

                    note = D_8017DB30_sndVoices[i].pitchNote;
                    t = D_8017EBA8_sndVibWaveData[D_8017EBA4_sndVibWaveIndex[D_8017DB30_sndVoices[i].vibWave + 1] + (D_8017DB30_sndVoices[i].vibPhase >> 2)];

                    if (D_8017DB30_sndVoices[i].noteKind == 0) {
                        if (D_8017DB30_sndVoices[i].bend >= 0x40) {
                            q = (D_8017DB30_sndVoices[i].bend - 0x40) * D_8017DB30_sndVoices[i].bendRange / 64; note += q; fa = (D_8017DB30_sndVoices[i].bend - 0x40) * D_8017DB30_sndVoices[i].bendRange / 4; fb = q << 4;
                        } else {
w = (0x40 - D_8017DB30_sndVoices[i].bend) * D_8017DB30_sndVoices[i].bendRange / 64; note -= w; fb = (0x40 - D_8017DB30_sndVoices[i].bend) * D_8017DB30_sndVoices[i].bendRange / 4; fa = w << 4;
                        }
fine += fa - fb;
                        bendRange = 1;
                    }

                    bend = (t * D_8017DB30_sndVoices[i].vibDepth) / 255 - (((D_8017DB30_sndVoices[i].vibDepth + 1) >> 1) - 0x40);
                }

                if (D_8017DB30_sndVoices[i].portaOn != 0 && D_8017DB30_sndVoices[i].portaLeft != 0) {
                    D_8017DB30_sndVoices[i].portaLeft--;

                    if (D_8017DB30_sndVoices[i].portaAmount & 0x80) {
note = D_8017DB30_sndVoices[i].pitchNote - ((D_8017DB30_sndVoices[i].portaLen - D_8017DB30_sndVoices[i].portaLeft) * (0x100 - D_8017DB30_sndVoices[i].portaAmount) / 10) / D_8017DB30_sndVoices[i].portaLen; fine -= ((D_8017DB30_sndVoices[i].portaLen - D_8017DB30_sndVoices[i].portaLeft) * (u8)-(u8)D_8017DB30_sndVoices[i].portaAmount * 192) / (D_8017DB30_sndVoices[i].portaLen * 120) % 16;
                    } else {
note = D_8017DB30_sndVoices[i].pitchNote + ((D_8017DB30_sndVoices[i].portaLen - D_8017DB30_sndVoices[i].portaLeft) * D_8017DB30_sndVoices[i].portaAmount / 10) / D_8017DB30_sndVoices[i].portaLen; fine += ((D_8017DB30_sndVoices[i].portaLen - D_8017DB30_sndVoices[i].portaLeft) * D_8017DB30_sndVoices[i].portaAmount * 192) / (D_8017DB30_sndVoices[i].portaLen * 120) % 16;
                    }

                    if (note < 0xD) {
                        note = 0xC;
                    }

                    if (note > 0xF2) {
                        note = 0xF3;
                    }

                    p->portaNote = note;

                    if (D_8017DB30_sndVoices[i].portaLeft == 0) {
                        D_8017DB30_sndVoices[i].pitchNote = note;
                        D_8017DB30_sndVoices[i].portaOn = 0;
                    }
                }
            }

            if (D_8017DB30_sndVoices[i].useScale == 1 || p->pitchScaleOn == 1) {
                scale = p->pitchScale;
            } else {
                scale = 0x1000;
            }

            res = ((u16)Snd_CalcPitch_8012FD68(root, note, fine, bend, bendRange) * scale) >> 12;
            tp = D_8017EBB4_spuRegs->voice + i;
            tp->pitch = res;
        }

        if (D_8017DB30_sndVoices[i].volSlideOn == 1 || D_8017DB30_sndVoices[i].panSlideOn == 1 || p->volScaleOn == 1) {
            if (D_8017DB30_sndVoices[i].volSlideOn != 0) {
                if (D_8017DB30_sndVoices[i].volSlideTarget == D_8017DB30_sndVoices[i].volSlideFrom) {
                    D_8017DB30_sndVoices[i].volSlideOn = 0;
                } else if (D_8017DB30_sndVoices[i].volSlideRemain != 0) {
                    D_8017DB30_sndVoices[i].volVel = Snd_LerpU8_801322CC(D_8017DB30_sndVoices[i].volSlideTarget, D_8017DB30_sndVoices[i].volSlideFrom, D_8017DB30_sndVoices[i].volSlideLen, D_8017DB30_sndVoices[i].volSlideRemain);
                    D_8017DB30_sndVoices[i].volSlideRemain--;
                } else {
                    D_8017DB30_sndVoices[i].volVel = D_8017DB30_sndVoices[i].volSlideTarget;
                    D_8017DB30_sndVoices[i].volSlideOn = 0;
                }
            }

            if (D_8017DB30_sndVoices[i].panSlideOn != 0) {
                if (D_8017DB30_sndVoices[i].panSlideTarget == D_8017DB30_sndVoices[i].panSlideFrom) {
                    D_8017DB30_sndVoices[i].panSlideOn = 0;
                } else {
                    if (D_8017DB30_sndVoices[i].panSlideLeft != 0) {
                        D_8017DB30_sndVoices[i].pan = Snd_LerpU8_801322CC(D_8017DB30_sndVoices[i].panSlideTarget, D_8017DB30_sndVoices[i].panSlideFrom, D_8017DB30_sndVoices[i].panSlideLen, D_8017DB30_sndVoices[i].panSlideLeft);
                        D_8017DB30_sndVoices[i].panSlideLeft--;
                    } else {
                        D_8017DB30_sndVoices[i].pan = D_8017DB30_sndVoices[i].panSlideTarget;
                        D_8017DB30_sndVoices[i].panSlideOn = 0;
                    }

                    D_8017DB30_sndVoices[i].panL = D_8013FF00_panTable[D_8017DB30_sndVoices[i].pan >> 2][0];
                    D_8017DB30_sndVoices[i].panR = D_8013FF00_panTable[D_8017DB30_sndVoices[i].pan >> 2][1];
                }
            }

            l = Snd_VoiceSpuVolume_80132224(i, 0);
            r = Snd_VoiceSpuVolume_80132224(i, 1);

            if (D_8017DB30_sndVoices[i].useScale == 1 || p->volScaleOn == 1) {
                l = Snd_ApplyVolScale_801329A8(l, p->volScaleL);
                r = Snd_ApplyVolScale_801329A8(r, p->volScaleR);
            }

            if (c->mono != 0) {
                l = r = Snd_MaxVolume_80132920(l, r);
            }

            tq = D_8017EBB4_spuRegs->voice + i;
            tq->volL = l;
            tq->volR = r;
        }

        p -= D_8017DB30_sndVoices[i].seq;
    }
}
