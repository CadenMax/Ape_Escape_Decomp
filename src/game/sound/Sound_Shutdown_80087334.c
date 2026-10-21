#include "ctx.h"
#include "sound.h"

extern void Snd_SetSeqVolume_800A2508(s16, s16);
extern void Snd_StopOrPauseSeq_800A2C4C(s16, s16);
extern s16 Snd_CloseSeq_800A201C(s16);
extern s16 Snd_CloseBank_800A1DAC(s16);
extern void Snd_SetReverbType_800A2110(s32);
extern void Snd_SetReverbDepth_800A21D4(s32, s32);
extern void Sound_StopAllSE_800A350C(s32);
extern void VSync(s32);
extern void Snd_Shutdown_800A17F8(void);
extern SoundState D_800BF730_sound;

s32 Sound_Shutdown_80087334(void) {
    if (D_800BF730_sound.bgmSeq >= 0) {
        Snd_SetSeqVolume_800A2508(D_800BF730_sound.bgmSeq, 0);
        Snd_StopOrPauseSeq_800A2C4C(D_800BF730_sound.bgmSeq, 0);

        while (Snd_CloseSeq_800A201C(D_800BF730_sound.bgmSeq) < 0) {
        }

        D_800BF730_sound.bgmSeq = -1;
        D_800BF730_sound.startedBgmSeq = -1;
    }

    Sound_StopAllSE_800A350C(1);
    VSync(0);

    if (D_800BF730_sound.bank[2] >= 0) {
        while (Snd_CloseBank_800A1DAC(D_800BF730_sound.bank[2]) < 0) {
        }
    }

    if (D_800BF730_sound.bank[1] >= 0) {
        while (Snd_CloseBank_800A1DAC(D_800BF730_sound.bank[1]) < 0) {
        }
    }

    if (D_800BF730_sound.bank[0] >= 0) {
        while (Snd_CloseBank_800A1DAC(D_800BF730_sound.bank[0]) < 0) {
        }
    }

    Snd_SetReverbType_800A2110(4);
    Snd_SetReverbDepth_800A21D4(0, 0);
    Snd_Shutdown_800A17F8();
    return 0;
}
