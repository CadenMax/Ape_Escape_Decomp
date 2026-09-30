#include "ctx.h"
#include "sound.h"

typedef struct Out {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xA];
} Out;

extern SndSeq D_800F5B80[];
extern SndVoice D_800E08B0[];
extern SndCtl D_800F7680;
extern Out *D_800E1934;
extern u16 *D_800E1924;
extern u8 *D_800E1928;
extern u8 D_800B4250[][2];

extern s16 Snd_CalcPitch_8009E674(s32, s32, s32, s32, s32);
extern s16 Snd_VoiceSpuVolume_800A0B44(u16, u16);
extern s16 Snd_ApplyVolScale_800A12DC(u16, s32);
extern s16 Snd_MonoMix_800A1254(s16, s16);
extern u8 func_800A0BEC(u8, u8, u8, u8);

void Snd_UpdateVoices_8009CEF8(void) {
    SndSeq *p;
    SndCtl *c;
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

    p = D_800F5B80;
    c = &D_800F7680;
    for (i = 0; i < 0x18; i++) {
        if (D_800E08B0[i].active != 1) {
            continue;
        }
        p += D_800E08B0[i].seq;
        if (D_800E08B0[i].vibOn == 1 || D_800E08B0[i].portaOn == 1 || p->pitchScaleOn == 1) {
            fine = D_800E08B0[i].fine;
            note = D_800E08B0[i].note;
            pan = D_800E08B0[i].root;
            vol = D_800E08B0[i].bend;
            flag = D_800E08B0[i].bendRange;
            if (D_800E08B0[i].vibOn == 1 || D_800E08B0[i].portaOn == 1) {
                if (pan <= note) {
                    pan = 0x78 - (note - pan);
                } else {
                    pan = pan - note + 0x78;
                }
                if (D_800E08B0[i].vibOn != 0) {
                    if (c->rate == 0x3C && (D_800E08B0[i].vibRate & 0xFFF) == 0x78) {
                        if (D_800E08B0[i].vibRate & 0xF000) {
                            D_800E08B0[i].vibRate = (D_800E08B0[i].vibRate & 0xFFF) | ((D_800E08B0[i].vibRate & 0xF000) - 0x1000);
                            D_800E08B0[i].vibPhase += D_800E08B0[i].vibRate & 0xFFF;
                        } else {
                            D_800E08B0[i].vibRate |= 0x6000;
                        }
                    } else {
                        D_800E08B0[i].vibPhase += D_800E08B0[i].vibRate & 0xFFF;
                    }
                    if (D_800E08B0[i].vibPhase >= 0xF0) {
                        D_800E08B0[i].vibPhase = (D_800E08B0[i].vibRate & 0xFFF) >> 1;
                    }
                    note = D_800E08B0[i].pitchNote;
                    t = D_800E1928[D_800E1924[D_800E08B0[i].vibWave + 1] + (D_800E08B0[i].vibPhase >> 2)];
                    if (D_800E08B0[i].unk1C == 0) {
                        if (D_800E08B0[i].bend >= 0x40) {
                            q = (D_800E08B0[i].bend - 0x40) * D_800E08B0[i].bendRange / 64; note += q; fa = (D_800E08B0[i].bend - 0x40) * D_800E08B0[i].bendRange / 4; fb = q << 4;
                        } else {
w = (0x40 - D_800E08B0[i].bend) * D_800E08B0[i].bendRange / 64; note -= w; fb = (0x40 - D_800E08B0[i].bend) * D_800E08B0[i].bendRange / 4; fa = w << 4;
                        }
fine += fa - fb;
                        flag = 1;
                    }
                    vol = (t * D_800E08B0[i].vibDepth) / 255 - (((D_800E08B0[i].vibDepth + 1) >> 1) - 0x40);
                }
                if (D_800E08B0[i].portaOn != 0 && D_800E08B0[i].portaLeft != 0) {
                    D_800E08B0[i].portaLeft--;
                    if (D_800E08B0[i].portaAmount & 0x80) {
note = D_800E08B0[i].pitchNote - ((D_800E08B0[i].portaLen - D_800E08B0[i].portaLeft) * (0x100 - D_800E08B0[i].portaAmount) / 10) / D_800E08B0[i].portaLen; fine -= ((D_800E08B0[i].portaLen - D_800E08B0[i].portaLeft) * (u8)-(u8)D_800E08B0[i].portaAmount * 192) / (D_800E08B0[i].portaLen * 120) % 16;
                    } else {
note = D_800E08B0[i].pitchNote + ((D_800E08B0[i].portaLen - D_800E08B0[i].portaLeft) * D_800E08B0[i].portaAmount / 10) / D_800E08B0[i].portaLen; fine += ((D_800E08B0[i].portaLen - D_800E08B0[i].portaLeft) * D_800E08B0[i].portaAmount * 192) / (D_800E08B0[i].portaLen * 120) % 16;
                    }
                    if (note < 0xD) {
                        note = 0xC;
                    }
                    if (note > 0xF2) {
                        note = 0xF3;
                    }
                    p->portaNote = note;
                    if (D_800E08B0[i].portaLeft == 0) {
                        D_800E08B0[i].pitchNote = note;
                        D_800E08B0[i].portaOn = 0;
                    }
                }
            }
            if (D_800E08B0[i].useScale == 1 || p->pitchScaleOn == 1) {
                scale = p->pitchScale;
            } else {
                scale = 0x1000;
            }
            res = ((u16)Snd_CalcPitch_8009E674(pan, note, fine, vol, flag) * scale) >> 12;
            tp = D_800E1934 + i;
            tp->unk4 = res;
        }
        if (D_800E08B0[i].isSE == 1) {
            if (D_800E08B0[i].volSlideOn == 1 || D_800E08B0[i].panSlideOn == 1 || p->volScaleOn == 1) {
                if (D_800E08B0[i].volSlideOn != 0) {
                    if (D_800E08B0[i].volSlideTarget == D_800E08B0[i].volSlideFrom) {
                        D_800E08B0[i].volSlideOn = 0;
                    } else if (D_800E08B0[i].volSlideLeft != 0) {
                        D_800E08B0[i].volVel = func_800A0BEC(D_800E08B0[i].volSlideTarget, D_800E08B0[i].volSlideFrom, D_800E08B0[i].volSlideLen, D_800E08B0[i].volSlideLeft);
                        D_800E08B0[i].volSlideLeft--;
                    } else {
                        D_800E08B0[i].volVel = D_800E08B0[i].volSlideTarget;
                        D_800E08B0[i].volSlideOn = 0;
                    }
                }
                if (D_800E08B0[i].panSlideOn != 0) {
                    if (D_800E08B0[i].panSlideTarget == D_800E08B0[i].panSlideFrom) {
                        D_800E08B0[i].panSlideOn = 0;
                    } else {
                        if (D_800E08B0[i].panSlideLeft != 0) {
                            D_800E08B0[i].pan = func_800A0BEC(D_800E08B0[i].panSlideTarget, D_800E08B0[i].panSlideFrom, D_800E08B0[i].panSlideLen, D_800E08B0[i].panSlideLeft);
                            D_800E08B0[i].panSlideLeft--;
                        } else {
                            D_800E08B0[i].pan = D_800E08B0[i].panSlideTarget;
                            D_800E08B0[i].panSlideOn = 0;
                        }
                        D_800E08B0[i].panL = D_800B4250[D_800E08B0[i].pan >> 2][0];
                        D_800E08B0[i].panR = D_800B4250[D_800E08B0[i].pan >> 2][1];
                    }
                }
                l = Snd_VoiceSpuVolume_800A0B44(i, 0);
                r = Snd_VoiceSpuVolume_800A0B44(i, 1);
                if (D_800E08B0[i].useScale == 1 || p->volScaleOn == 1) {
                    l = Snd_ApplyVolScale_800A12DC(l, p->volScaleL);
                    r = Snd_ApplyVolScale_800A12DC(r, p->volScaleR);
                }
                if (c->mono != 0) {
                    l = r = Snd_MonoMix_800A1254(l, r);
                }
                tq = D_800E1934 + i;
                tq->unk0 = l;
                tq->unk2 = r;
            }
        }
        p -= D_800E08B0[i].seq;
    }
}
