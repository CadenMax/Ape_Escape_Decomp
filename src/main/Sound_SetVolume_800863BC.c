#include "ctx.h"

typedef struct Unk800BF730 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk800BF730;

extern Unk800BF730 D_800BF730_sound;
extern void Snd_SetSeqVolume_800A2508(s16, s16);
extern void Snd_SetBankSEVolume_800A2720(s16, s16);

// Sets two volumes, each clamped to 0..0x7F. bgmVol is the BGM volume: the Sound
// Test's "R1 bgm Mute on/off" toggles it between 0 and 0x30 (with seVol 0x7F).
// seVol is the sound-effect volume: it goes to the effect banks whose handles
// Sound_LoadBank stores at D_800BF730_sound +0 / +4.
s32 Sound_SetVolume_800863BC(s32 seVol, s32 bgmVol) {
    if (seVol >= 0x80) {
        seVol = 0x7F;
    }
    if (seVol != D_800BF730_sound.unk10) {
        D_800BF730_sound.unk10 = seVol;
        if (D_800BF730_sound.unk0 >= 0) {
            Snd_SetBankSEVolume_800A2720(D_800BF730_sound.unk0, seVol);
        }
        if (D_800BF730_sound.unk4 >= 0) {
            Snd_SetBankSEVolume_800A2720(D_800BF730_sound.unk4, D_800BF730_sound.unk10);
        }
    }
    if (bgmVol >= 0x80) {
        bgmVol = 0x7F;
    }
    if (bgmVol == D_800BF730_sound.unkE) {
        return 0;
    }
    D_800BF730_sound.unkE = bgmVol;
    if (D_800BF730_sound.unk6 < 0) {
        return 0;
    }
    Snd_SetSeqVolume_800A2508(D_800BF730_sound.unk6, bgmVol);
    return 0;
}
