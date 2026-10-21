#include "ctx.h"
#include "sound.h"
#include "game.h"

extern SoundState D_800BF730_sound;
extern Game D_800EC410_game;

extern s16 Snd_OpenSeq_800A1E90(s16, s32);
extern void Snd_SetSeqVolume_800A2508(s16, s16);

s32 Sound_OpenBGM_80087460(void) {
    s16 seq;
    s32 bgm;

    bgm = D_800EC410_game.bgmSeq;
    if ((bgm == 0) || (D_800BF730_sound.bank[1] < 0)) {
        return -1;
    }

    seq = Snd_OpenSeq_800A1E90(D_800BF730_sound.bank[1], bgm);
    D_800BF730_sound.bgmSeq = seq;

    if (seq < 0) {
        return 0;
    }

    D_800BF730_sound.layered = 0;
    Snd_SetSeqVolume_800A2508(seq, 0);
    return 0;
}
