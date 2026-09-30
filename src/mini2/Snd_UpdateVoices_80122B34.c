#include "ctx.h"
#include "sound.h"

typedef struct Out {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xA];
} Out;

extern SndSeq D_8016F3F8_sndSeqs[];
extern SndVoice D_8016E370_sndVoices[];
extern SndCtl D_80170F00_sndCtl;
extern Out *D_8016F3F4_spuRegs;
extern u16 *D_8016F3E4_sndVibWaveIndex;
extern u8 *D_8016F3E8_sndVibWaveData;
extern u8 D_801358CC_panTable[][2];

extern s16 Snd_CalcPitch_80124248(s32, s32, s32, s32, s32);
extern s16 Snd_VoiceSpuVolume_80126704(u8, u16);
extern s16 Snd_ApplyVolScale_80126E88(u16, s32);
extern s16 Snd_MonoMix_80126E00(s16, s16);
extern u8 Snd_LerpU8_801267AC(u8, u8, u8, u8);

void Snd_UpdateVoices_80122B34(void) {
    SndSeq *p;
    SndCtl *c;
    u8 h;
    Out *tp;
    Out *tq;
    s16 res;
    s16 i;
    u8 note;
    s8 fine;
    u8 pan;
    u8 vol;
    u8 flag;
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

    p = D_8016F3F8_sndSeqs;
    c = &D_80170F00_sndCtl;
    for (i = 0; i < 0x18; i++) {
        if (D_8016E370_sndVoices[i].active != 1) {
            continue;
        }
        p += D_8016E370_sndVoices[i].seq;
        if (D_8016E370_sndVoices[i].vibOn == 1 || D_8016E370_sndVoices[i].portaOn == 1 || p->pitchScaleOn == 1) {
            fine = D_8016E370_sndVoices[i].fine;
            note = D_8016E370_sndVoices[i].note;
            pan = D_8016E370_sndVoices[i].root;
            vol = D_8016E370_sndVoices[i].bend;
            flag = D_8016E370_sndVoices[i].bendRange;
            if (D_8016E370_sndVoices[i].vibOn == 1 || D_8016E370_sndVoices[i].portaOn == 1) {
                if (pan <= note) {
                    pan = 0x78 - (note - pan);
                } else {
                    pan = pan - note + 0x78;
                }
                if (D_8016E370_sndVoices[i].vibOn != 0) {
                    if (c->rate == 0x3C) {
                        if (D_8016E370_sndVoices[i].vibRate & 0xF000) {
                            h = (D_8016E370_sndVoices[i].vibRate >> 12) - 1; D_8016E370_sndVoices[i].vibRate = (D_8016E370_sndVoices[i].vibRate & 0xFFF) | (h << 12);
                            D_8016E370_sndVoices[i].vibPhase += D_8016E370_sndVoices[i].vibRate & 0xFFF;
                        } else {
                            D_8016E370_sndVoices[i].vibRate |= 0x6000;
                        }
                    } else {
                        D_8016E370_sndVoices[i].vibPhase += D_8016E370_sndVoices[i].vibRate & 0xFFF;
                    }
                    if (D_8016E370_sndVoices[i].vibPhase >= 0xF0) {
                        D_8016E370_sndVoices[i].vibPhase = (D_8016E370_sndVoices[i].vibRate & 0xFFF) >> 1;
                    }
                    note = D_8016E370_sndVoices[i].pitchNote;
                    t = D_8016F3E8_sndVibWaveData[D_8016F3E4_sndVibWaveIndex[D_8016E370_sndVoices[i].vibWave + 1] + (D_8016E370_sndVoices[i].vibPhase >> 2)];
                    if (D_8016E370_sndVoices[i].unk1C == 0) {
                        if (D_8016E370_sndVoices[i].bend >= 0x40) {
                            q = (D_8016E370_sndVoices[i].bend - 0x40) * D_8016E370_sndVoices[i].bendRange / 64; note += q; fa = (D_8016E370_sndVoices[i].bend - 0x40) * D_8016E370_sndVoices[i].bendRange / 4; fb = q << 4;
                        } else {
w = (0x40 - D_8016E370_sndVoices[i].bend) * D_8016E370_sndVoices[i].bendRange / 64; note -= w; fb = (0x40 - D_8016E370_sndVoices[i].bend) * D_8016E370_sndVoices[i].bendRange / 4; fa = w << 4;
                        }
fine += fa - fb;
                        flag = 1;
                    }
                    vol = (t * D_8016E370_sndVoices[i].vibDepth) / 255 - (((D_8016E370_sndVoices[i].vibDepth + 1) >> 1) - 0x40);
                }
                if (D_8016E370_sndVoices[i].portaOn != 0 && D_8016E370_sndVoices[i].portaLeft != 0) {
                    D_8016E370_sndVoices[i].portaLeft--;
                    if (D_8016E370_sndVoices[i].portaAmount & 0x80) {
note = D_8016E370_sndVoices[i].pitchNote - ((D_8016E370_sndVoices[i].portaLen - D_8016E370_sndVoices[i].portaLeft) * (0x100 - D_8016E370_sndVoices[i].portaAmount) / 10) / D_8016E370_sndVoices[i].portaLen; fine -= ((D_8016E370_sndVoices[i].portaLen - D_8016E370_sndVoices[i].portaLeft) * (u8)-(u8)D_8016E370_sndVoices[i].portaAmount * 192) / (D_8016E370_sndVoices[i].portaLen * 120) % 16;
                    } else {
note = D_8016E370_sndVoices[i].pitchNote + ((D_8016E370_sndVoices[i].portaLen - D_8016E370_sndVoices[i].portaLeft) * D_8016E370_sndVoices[i].portaAmount / 10) / D_8016E370_sndVoices[i].portaLen; fine += ((D_8016E370_sndVoices[i].portaLen - D_8016E370_sndVoices[i].portaLeft) * D_8016E370_sndVoices[i].portaAmount * 192) / (D_8016E370_sndVoices[i].portaLen * 120) % 16;
                    }
                    if (note < 0xD) {
                        note = 0xC;
                    }
                    if (note > 0xF2) {
                        note = 0xF3;
                    }
                    p->portaNote = note;
                    if (D_8016E370_sndVoices[i].portaLeft == 0) {
                        D_8016E370_sndVoices[i].pitchNote = note;
                        D_8016E370_sndVoices[i].portaOn = 0;
                    }
                }
            }
            if (D_8016E370_sndVoices[i].useScale == 1 || p->pitchScaleOn == 1) {
                scale = p->pitchScale;
            } else {
                scale = 0x1000;
            }
            res = ((u16)Snd_CalcPitch_80124248(pan, note, fine, vol, flag) * scale) >> 12;
            tp = D_8016F3F4_spuRegs + i;
            tp->unk4 = res;
        }
        if (D_8016E370_sndVoices[i].volSlideOn == 1 || D_8016E370_sndVoices[i].panSlideOn == 1 || p->volScaleOn == 1) {
            if (D_8016E370_sndVoices[i].volSlideOn != 0) {
                if (D_8016E370_sndVoices[i].volSlideTarget == D_8016E370_sndVoices[i].volSlideFrom) {
                    D_8016E370_sndVoices[i].volSlideOn = 0;
                } else if (D_8016E370_sndVoices[i].volSlideLeft != 0) {
                    D_8016E370_sndVoices[i].volVel = Snd_LerpU8_801267AC(D_8016E370_sndVoices[i].volSlideTarget, D_8016E370_sndVoices[i].volSlideFrom, D_8016E370_sndVoices[i].volSlideLen, D_8016E370_sndVoices[i].volSlideLeft);
                    D_8016E370_sndVoices[i].volSlideLeft--;
                } else {
                    D_8016E370_sndVoices[i].volVel = D_8016E370_sndVoices[i].volSlideTarget;
                    D_8016E370_sndVoices[i].volSlideOn = 0;
                }
            }
            if (D_8016E370_sndVoices[i].panSlideOn != 0) {
                if (D_8016E370_sndVoices[i].panSlideTarget == D_8016E370_sndVoices[i].panSlideFrom) {
                    D_8016E370_sndVoices[i].panSlideOn = 0;
                } else {
                    if (D_8016E370_sndVoices[i].panSlideLeft != 0) {
                        D_8016E370_sndVoices[i].pan = Snd_LerpU8_801267AC(D_8016E370_sndVoices[i].panSlideTarget, D_8016E370_sndVoices[i].panSlideFrom, D_8016E370_sndVoices[i].panSlideLen, D_8016E370_sndVoices[i].panSlideLeft);
                        D_8016E370_sndVoices[i].panSlideLeft--;
                    } else {
                        D_8016E370_sndVoices[i].pan = D_8016E370_sndVoices[i].panSlideTarget;
                        D_8016E370_sndVoices[i].panSlideOn = 0;
                    }
                    D_8016E370_sndVoices[i].panL = D_801358CC_panTable[D_8016E370_sndVoices[i].pan >> 2][0];
                    D_8016E370_sndVoices[i].panR = D_801358CC_panTable[D_8016E370_sndVoices[i].pan >> 2][1];
                }
            }
            l = Snd_VoiceSpuVolume_80126704(i, 0);
            r = Snd_VoiceSpuVolume_80126704(i, 1);
            if (D_8016E370_sndVoices[i].useScale == 1 || p->volScaleOn == 1) {
                l = Snd_ApplyVolScale_80126E88(l, p->volScaleL);
                r = Snd_ApplyVolScale_80126E88(r, p->volScaleR);
            }
            if (c->mono != 0) {
                l = r = Snd_MonoMix_80126E00(l, r);
            }
            tq = D_8016F3F4_spuRegs + i;
            tq->unk0 = l;
            tq->unk2 = r;
        }
        p -= D_8016E370_sndVoices[i].seq;
    }
}
