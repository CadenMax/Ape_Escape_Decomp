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
    s16 unk16;
} Unk800BF730;

extern Unk800BF730 D_800BF730_sound;
extern void Snd_SetBankSEVolume_800A2720(s16, s16);
extern void Snd_SetSeqVolume_800A2508(s16, s16);

s32 Sound_ResetVolume_80086500(s32 apply) {
    D_800BF730_sound.unkE = 0x4B;
    D_800BF730_sound.unk10 = 0x7F;
    if (apply != 0) {
        if (D_800BF730_sound.unk0 >= 0) {
            Snd_SetBankSEVolume_800A2720(D_800BF730_sound.unk0, 0x7F);
        }
        if (D_800BF730_sound.unk4 >= 0) {
            Snd_SetBankSEVolume_800A2720(D_800BF730_sound.unk4, D_800BF730_sound.unk10);
        }
        if (D_800BF730_sound.unk6 < 0) {
            return 0;
        }
        Snd_SetSeqVolume_800A2508(D_800BF730_sound.unk6, D_800BF730_sound.unkE);
    }
    return 0;
}
