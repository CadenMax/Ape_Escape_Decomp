#include "ctx.h"

typedef struct Unk800BF730 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 pad8[7];
    s16 unk16;
} Unk800BF730;

extern Unk800BF730 D_800BF730_sound;

extern void Snd_SetSeqVolume_800A2508(s16, s16);
extern void Snd_StopSeq_800A2C4C(s16, s16);
extern s16 Snd_CloseSeq_800A201C(s16);
extern s16 Snd_CloseBank_800A1DAC(s16);
extern void Sound_StopAllSE_800A350C(s32);
extern void Sound_ClearLoops_8008826C(void);
extern void func_8002E540(s32);

s32 Sound_StopAndUnload_800870A8(s32 arg0) {
    if (D_800BF730_sound.unk6 >= 0) {
        Snd_SetSeqVolume_800A2508(D_800BF730_sound.unk6, 0);
        Snd_StopSeq_800A2C4C(D_800BF730_sound.unk6, 1);
    }
    switch (arg0) {
    case 1:
        if (D_800BF730_sound.unk6 >= 0) {
            while (Snd_CloseSeq_800A201C(D_800BF730_sound.unk6) < 0) {
                ;
            }
            D_800BF730_sound.unk6 = -1;
            D_800BF730_sound.unk16 = -1;
        }
        Sound_ClearLoops_8008826C();
        Sound_StopAllSE_800A350C(1);
        func_8002E540(0);
        if (D_800BF730_sound.unk4 >= 0) {
            while (Snd_CloseBank_800A1DAC(D_800BF730_sound.unk4) < 0) {
                ;
            }
        }
        if (D_800BF730_sound.unk2 >= 0) {
            while (Snd_CloseBank_800A1DAC(D_800BF730_sound.unk2) < 0) {
                ;
            }
        }
        D_800BF730_sound.unk4 = -1;
        D_800BF730_sound.unk2 = -1;
        break;
    case 0:
        if (D_800BF730_sound.unk6 >= 0) {
            while (Snd_CloseSeq_800A201C(D_800BF730_sound.unk6) < 0) {
                ;
            }
            D_800BF730_sound.unk6 = -1;
            D_800BF730_sound.unk16 = -1;
        }
        Sound_ClearLoops_8008826C();
        Sound_StopAllSE_800A350C(1);
        func_8002E540(0);
        if (D_800BF730_sound.unk4 >= 0) {
            while (Snd_CloseBank_800A1DAC(D_800BF730_sound.unk4) < 0) {
                ;
            }
        }
        if (D_800BF730_sound.unk2 >= 0) {
            while (Snd_CloseBank_800A1DAC(D_800BF730_sound.unk2) < 0) {
                ;
            }
        }
        if (D_800BF730_sound.unk0 >= 0) {
            while (Snd_CloseBank_800A1DAC(D_800BF730_sound.unk0) < 0) {
                ;
            }
        }
        D_800BF730_sound.unk4 = -1;
        D_800BF730_sound.unk2 = -1;
        D_800BF730_sound.unk0 = -1;
        break;
    case 2:
        break;
    case 3:
        if (D_800BF730_sound.unk6 >= 0) {
            while (Snd_CloseSeq_800A201C(D_800BF730_sound.unk6) < 0) {
                ;
            }
            D_800BF730_sound.unk6 = -1;
            D_800BF730_sound.unk16 = -1;
        }
        break;
    }
    return 0;
}
