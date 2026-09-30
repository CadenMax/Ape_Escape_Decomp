#include "ctx.h"

typedef struct {
    char pad0[0xE];
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 unk14;
} Struct_800BF730;

extern Struct_800BF730 D_800BF730_sound;

s32 Sound_SaveVolume_800865B4(void) {
    D_800BF730_sound.unk14 = D_800BF730_sound.unk10;
    D_800BF730_sound.unk12 = D_800BF730_sound.unkE;
    return 0;
}
