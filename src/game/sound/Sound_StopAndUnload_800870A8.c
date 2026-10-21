#include "ctx.h"
#include "sound.h"

extern SoundState D_800BF730_sound;

extern void Snd_SetSeqVolume_800A2508(s16, s16);
extern void Snd_StopOrPauseSeq_800A2C4C(s16, s16);
extern s16 Snd_CloseSeq_800A201C(s16);
extern s16 Snd_CloseBank_800A1DAC(s16);
extern void Sound_StopAllSE_800A350C(s32);
extern void Sound_ClearLoops_8008826C(void);
extern void VSync(s32);

s32 Sound_StopAndUnload_800870A8(s32 mode) {
    if (D_800BF730_sound.bgmSeq >= 0) {
        Snd_SetSeqVolume_800A2508(D_800BF730_sound.bgmSeq, 0);
        Snd_StopOrPauseSeq_800A2C4C(D_800BF730_sound.bgmSeq, 1);
    }

    switch (mode) {
    case 1:
        if (D_800BF730_sound.bgmSeq >= 0) {
            while (Snd_CloseSeq_800A201C(D_800BF730_sound.bgmSeq) < 0) {
                ;
            }

            D_800BF730_sound.bgmSeq = -1;
            D_800BF730_sound.startedBgmSeq = -1;
        }

        Sound_ClearLoops_8008826C();
        Sound_StopAllSE_800A350C(1);
        VSync(0);

        if (D_800BF730_sound.bank[2] >= 0) {
            while (Snd_CloseBank_800A1DAC(D_800BF730_sound.bank[2]) < 0) {
                ;
            }
        }

        if (D_800BF730_sound.bank[1] >= 0) {
            while (Snd_CloseBank_800A1DAC(D_800BF730_sound.bank[1]) < 0) {
                ;
            }
        }

        D_800BF730_sound.bank[2] = -1;
        D_800BF730_sound.bank[1] = -1;
        break;
    case 0:
        if (D_800BF730_sound.bgmSeq >= 0) {
            while (Snd_CloseSeq_800A201C(D_800BF730_sound.bgmSeq) < 0) {
                ;
            }

            D_800BF730_sound.bgmSeq = -1;
            D_800BF730_sound.startedBgmSeq = -1;
        }

        Sound_ClearLoops_8008826C();
        Sound_StopAllSE_800A350C(1);
        VSync(0);

        if (D_800BF730_sound.bank[2] >= 0) {
            while (Snd_CloseBank_800A1DAC(D_800BF730_sound.bank[2]) < 0) {
                ;
            }
        }

        if (D_800BF730_sound.bank[1] >= 0) {
            while (Snd_CloseBank_800A1DAC(D_800BF730_sound.bank[1]) < 0) {
                ;
            }
        }

        if (D_800BF730_sound.bank[0] >= 0) {
            while (Snd_CloseBank_800A1DAC(D_800BF730_sound.bank[0]) < 0) {
                ;
            }
        }

        D_800BF730_sound.bank[2] = -1;
        D_800BF730_sound.bank[1] = -1;
        D_800BF730_sound.bank[0] = -1;
        break;
    case 2:
        break;
    case 3:
        if (D_800BF730_sound.bgmSeq >= 0) {
            while (Snd_CloseSeq_800A201C(D_800BF730_sound.bgmSeq) < 0) {
                ;
            }

            D_800BF730_sound.bgmSeq = -1;
            D_800BF730_sound.startedBgmSeq = -1;
        }
        break;
    }

    return 0;
}
