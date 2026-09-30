#include "ctx.h"

typedef struct {
    char pad0[0xE];
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Struct800BF730;

extern Struct800BF730 D_800BF730_sound;
extern s32 Sound_SetVolume_800863BC(s16 arg0, s16 arg1);

s32 Sound_RestoreVolume_800865D4(void) {
    D_800BF730_sound.unk10 = D_800BF730_sound.unk14;
    D_800BF730_sound.unkE = D_800BF730_sound.unk12;
    Sound_SetVolume_800863BC(D_800BF730_sound.unk14, D_800BF730_sound.unk12);
    return 0;
}
