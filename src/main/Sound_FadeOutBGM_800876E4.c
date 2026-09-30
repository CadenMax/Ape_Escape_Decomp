#include "ctx.h"

typedef struct UnkStruct800BF730 {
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
} UnkStruct800BF730;

extern UnkStruct800BF730 D_800BF730_sound;
extern void Snd_FadeSeqTo_800A3034(s32 arg0, s32 arg1, s32 arg2);

// Fades the music (handle D_800BF730_sound+6) to silence over 0x5A frames
// (e.g. when the title's idle timer starts the attract demo).
s32 Sound_FadeOutBGM_800876E4(void) {
    if (D_800BF730_sound.unk6 >= 0) {
        Snd_FadeSeqTo_800A3034(D_800BF730_sound.unk6, 0x5A, 0);
        D_800BF730_sound.unk16 = -1;
    }
    return 0;
}
