#include "ctx.h"
#include "game.h"

typedef struct UnkStruct800BF730 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} UnkStruct800BF730;

extern UnkStruct800BF730 D_800BF730_sound;
extern Game D_800EC410_game;

extern s16 Snd_OpenSeq_800A1E90(s16, s32);
extern void Snd_SetSeqVolume_800A2508(s16, s16);

s32 Sound_OpenBGM_80087460(void) {
    s16 seq;
    s32 bgm;

    bgm = D_800EC410_game.bgmSeq;
    if ((bgm == 0) || (D_800BF730_sound.unk2 < 0)) {
        return -1;
    }
    seq = Snd_OpenSeq_800A1E90(D_800BF730_sound.unk2, bgm);
    D_800BF730_sound.unk6 = seq;
    if (seq < 0) {
        return 0;
    }
    D_800BF730_sound.unk8 = 0;
    Snd_SetSeqVolume_800A2508(seq, 0);
    return 0;
}
