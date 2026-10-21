#include "ctx.h"
#include "sound.h"

extern SoundState D_800BF730_sound;
extern s16 D_800BF73A_soundMasterVol;

extern void Snd_SetTickRate_800A2380(s32);
extern void Snd_SetMasterVolume_800A24C0(s32, s32);
extern void Sound_ResetVolume_80086500(s32);
extern void Sound_ClearFrameSE_80088650(void);
extern void Snd_QueueSpuWrite_800A1910(void *, s32, s32);
extern s16 Snd_GetDmaBusy_800A1B04(void);
extern void Snd_SetSEVoiceLimit_800A206C(s32);
extern void Snd_SetReverbType_800A2110(s32);
extern void Snd_SetReverbDepth_800A21D4(s32, s32);
extern void Snd_SetInputEnable_800A29DC(s32, s32);
extern void Snd_SetCDVolume_800A2AF4(s32, s32);
extern void Snd_SetExtVolume_800A2B50(s32, s32);

s32 Sound_Init_80086110(void) {
    s32 *p;
    s32 i;

    Snd_SetTickRate_800A2380(1);
    Snd_SetMasterVolume_800A24C0(0, 0);
    D_800BF730_sound.masterVol = 0x7F;
    D_800BF730_sound.layerVol = 0x7F;
    D_800BF730_sound.layered = 0;
    D_800BF730_sound.bank[0] = -1;
    D_800BF730_sound.bank[1] = -1;
    D_800BF730_sound.bank[2] = -1;
    D_800BF730_sound.bgmSeq = -1;
    D_800BF730_sound.startedBgmSeq = -1;
    Sound_ResetVolume_80086500(0);
    Sound_ClearFrameSE_80088650();

    p = (s32 *)0x80154000;

    for (i = 0x3FFF; i >= 0; i--) {
        *p = 0;
        p++;
    }

    Snd_QueueSpuWrite_800A1910((void *)0x80154000, 0x6FFFF, 0x10000);

    while (Snd_GetDmaBusy_800A1B04() != 0) {
        ;
    }

    Snd_SetSEVoiceLimit_800A206C(0xC);
    Snd_SetReverbType_800A2110(4);
    Snd_SetReverbDepth_800A21D4(0xA, 0xA);
    Snd_SetInputEnable_800A29DC(1, 1);
    Snd_SetInputEnable_800A29DC(0, 0);
    Snd_SetCDVolume_800A2AF4(0x7F, 0x7F);
    Snd_SetExtVolume_800A2B50(0, 0);
    Snd_SetMasterVolume_800A24C0(D_800BF73A_soundMasterVol, D_800BF73A_soundMasterVol);
    return 0;
}
