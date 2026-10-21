#include "ctx.h"
#include "sound.h"
#include "game.h"

extern SoundState D_800BF730_sound;
extern Game D_800EC410_game;
extern s32 D_800E3974_cdLoadRoom;

extern s32 Game_IsPlayMode_800874E4(void);
extern s32 Save_ProgressByte_8009648C(s32);
extern void Snd_SetSeqVolume_800A2508(s16, s16);
extern void Snd_PlaySeq_800A2BAC(s16);
extern void Snd_FadeInSeq_800A2F1C(s16, s16, s16);

// Starts the BGM sequence and records it in startedBgmSeq. In play modes (Game_IsPlayMode) it fades in over
// 0x5A frames to bgmVol (a third of it when the load room is 0x46 and progress byte 8 is 5); otherwise by
// game mode: 3 (title) fades in to 0x6E, 8/0x10/0x1D/0x1E start at 0x4B, 9/0xA/0xC/0x12/0x14/0x17/0x19 start at
// bgmVol, any other mode fades in to 0x4B. Callers include Game_Transition, Room_Enter, Game_InGame,
// Sound_LoadBank(2) and stage-module boss events.
s32 Sound_StartBGM_80087534(void) {
    SoundState *p;
    u16 mode;

    p = &D_800BF730_sound;
    if (p->bgmSeq < 0) {
        return 0;
    }

    if (Game_IsPlayMode_800874E4() != 0) {
        if (D_800E3974_cdLoadRoom == 0x46 && Save_ProgressByte_8009648C(8) == 5) {
            Snd_FadeInSeq_800A2F1C(p->bgmSeq, 0x5A, p->bgmVol / 3);
        } else {
            Snd_FadeInSeq_800A2F1C(D_800BF730_sound.bgmSeq, 0x5A, D_800BF730_sound.bgmVol);
        }
    } else {
        mode = D_800EC410_game.gameMode;
        if (mode == 3) {
            Snd_FadeInSeq_800A2F1C(p->bgmSeq, 0x5A, 0x6E);
        } else if (mode == 8 || mode == 0x10 || (u16) (mode - 0x1D) < 2) {
            Snd_PlaySeq_800A2BAC(p->bgmSeq);
            Snd_SetSeqVolume_800A2508(p->bgmSeq, 0x4B);
        } else if ((u16) (mode - 9) < 2 || mode == 0x12 || mode == 0x17 ||
                   mode == 0xC || mode == 0x14 || mode == 0x19) {
            Snd_PlaySeq_800A2BAC(D_800BF730_sound.bgmSeq);
            Snd_SetSeqVolume_800A2508(D_800BF730_sound.bgmSeq, D_800BF730_sound.bgmVol);
        } else {
            Snd_FadeInSeq_800A2F1C(p->bgmSeq, 0x5A, 0x4B);
        }
    }

    D_800BF730_sound.startedBgmSeq = D_800BF730_sound.bgmSeq;
    return 0;
}
