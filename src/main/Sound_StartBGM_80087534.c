#include "ctx.h"
#include "game.h"

typedef struct Struct800BF730 {
    s8 pad0[6];
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u16 unk16;
} Struct800BF730;

extern Struct800BF730 D_800BF730_sound;
extern Game D_800EC410_game;
extern s32 D_800E3974_cdLoadRoom;

extern s32 Game_IsPlayMode_800874E4(void);
extern s32 Save_ProgressByte_8009648C(s32);
extern void Snd_SetSeqVolume_800A2508(s16, s16);
extern void Snd_PlaySeq_800A2BAC(s16);
extern void Snd_FadeInSeq_800A2F1C(s16, s16, s16);

// Fades the music back to a volume that depends on the game mode (title 0x6E,
// briefing / cutscene modes handled separately); used after scene changes.
s32 Sound_StartBGM_80087534(void) {
    Struct800BF730 *p;
    u16 mode;

    p = &D_800BF730_sound;
    if (p->unk6 < 0) {
        return 0;
    }
    if (Game_IsPlayMode_800874E4() != 0) {
        if (D_800E3974_cdLoadRoom == 0x46 && Save_ProgressByte_8009648C(8) == 5) {
            Snd_FadeInSeq_800A2F1C(p->unk6, 0x5A, p->unkE / 3);
        } else {
            Snd_FadeInSeq_800A2F1C(D_800BF730_sound.unk6, 0x5A, D_800BF730_sound.unkE);
        }
    } else {
        mode = D_800EC410_game.gameMode;
        if (mode == 3) {
            Snd_FadeInSeq_800A2F1C(p->unk6, 0x5A, 0x6E);
        } else if (mode == 8 || mode == 0x10 || (u16) (mode - 0x1D) < 2) {
            Snd_PlaySeq_800A2BAC(p->unk6);
            Snd_SetSeqVolume_800A2508(p->unk6, 0x4B);
        } else if ((u16) (mode - 9) < 2 || mode == 0x12 || mode == 0x17 ||
                   mode == 0xC || mode == 0x14 || mode == 0x19) {
            Snd_PlaySeq_800A2BAC(D_800BF730_sound.unk6);
            Snd_SetSeqVolume_800A2508(D_800BF730_sound.unk6, D_800BF730_sound.unkE);
        } else {
            Snd_FadeInSeq_800A2F1C(p->unk6, 0x5A, 0x4B);
        }
    }
    D_800BF730_sound.unk16 = D_800BF730_sound.unk6;
    return 0;
}
