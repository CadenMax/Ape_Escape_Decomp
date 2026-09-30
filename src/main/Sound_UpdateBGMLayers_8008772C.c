#include "ctx.h"

typedef struct StructBF730 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} StructBF730;

extern StructBF730 D_800BF730_sound;
extern s32 D_800EC310_playerStateFlags;

extern u16 Snd_GetChannelProgram_800A31B8(s16, s16, s16);
extern void Snd_FadeChannel_800A26AC(s16, s16, s16, s16);

// Crossfades BGM channels while player stateFlags & 0xF0 == 0x80: channels whose program is 0x14-0x27 fade out and 0x28-0x3B fade in (Snd_FadeChannel_800A26AC), and back when the state ends. Called from Sound_UpdateLoops.
s32 Sound_UpdateBGMLayers_8008772C(void) {
    s16 i;
    u16 temp;

    if (D_800BF730_sound.unk6 < 0) {
        return 0;
    }
    if (D_800BF730_sound.unk8 == 0) {
        if ((D_800EC310_playerStateFlags & 0xF0) != 0x80) {
            return 0;
        }
        D_800BF730_sound.unk8 = 1;
        for (i = 0; i < 0x10; i++) {
            temp = Snd_GetChannelProgram_800A31B8(D_800BF730_sound.unk6, i, 0);
            if ((u16) (temp - 0x14) < 0x14) {
                Snd_FadeChannel_800A26AC(D_800BF730_sound.unk6, i, 0, 0xF);
            } else if ((u16) (temp - 0x28) < 0x14) {
                Snd_FadeChannel_800A26AC(D_800BF730_sound.unk6, i, D_800BF730_sound.unkC, 0xF);
            }
        }
        return 0;
    }
    if ((D_800EC310_playerStateFlags & 0xF0) != 0x80) {
        D_800BF730_sound.unk8 = 0;
        for (i = 0; i < 0x10; i++) {
            temp = Snd_GetChannelProgram_800A31B8(D_800BF730_sound.unk6, i, 0);
            if ((u16) (temp - 0x14) < 0x14) {
                Snd_FadeChannel_800A26AC(D_800BF730_sound.unk6, i, D_800BF730_sound.unkC, 0xA);
            } else if ((u16) (temp - 0x28) < 0x14) {
                Snd_FadeChannel_800A26AC(D_800BF730_sound.unk6, i, 0, 0xA);
            }
        }
    }
    return 0;
}
