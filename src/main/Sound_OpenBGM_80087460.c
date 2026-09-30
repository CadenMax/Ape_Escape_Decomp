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
    s16 temp_v0;
    s32 temp_a1;

    temp_a1 = D_800EC410_game.bgmSeq;
    if ((temp_a1 == 0) || (D_800BF730_sound.unk2 < 0)) {
        return -1;
    }
    temp_v0 = Snd_OpenSeq_800A1E90(D_800BF730_sound.unk2, temp_a1);
    D_800BF730_sound.unk6 = temp_v0;
    if (temp_v0 < 0) {
        return 0;
    }
    D_800BF730_sound.unk8 = 0;
    Snd_SetSeqVolume_800A2508(temp_v0, 0);
    return 0;
}
