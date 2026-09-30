#include "ctx.h"

typedef struct {
    s8 pad[0xE];
    s16 unkE;
    s16 unk10;
} Struct800BF730;

extern Struct800BF730 D_800BF730_sound;

typedef struct {
    s32 unk0;
    s32 unk4;
} OutStruct;

s32 Sound_GetVolume_8008658C(OutStruct *arg0) {
    arg0->unk0 = (s32) D_800BF730_sound.unk10;
    arg0->unk4 = (s32) D_800BF730_sound.unkE;
    return 0;
}
