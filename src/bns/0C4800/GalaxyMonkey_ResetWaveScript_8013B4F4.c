#include "ctx.h"

typedef struct UnkStruct8013F420 {
    void *unk00;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0A;
    s32 unk0C;
    s32 unk10;
    void *unk14;
    s32 unk18;
    s32 unk1C;
} UnkStruct8013F420;

extern UnkStruct8013F420 D_8013F420_playState;
extern u8 D_8013F1C4_waveScript[];
extern u8 D_8013EF20_strLevel000[];

void GalaxyMonkey_ResetWaveScript_8013B4F4(void) {
    D_8013F420_playState.unk00 = D_8013F1C4_waveScript;
    D_8013F420_playState.unk06 = 0x1000;
    D_8013F420_playState.unk14 = D_8013EF20_strLevel000;
    D_8013F420_playState.unk0C = 0;
    D_8013F420_playState.unk04 = 0;
    D_8013F420_playState.unk08 = 0;
    D_8013F420_playState.unk10 = 0;
    D_8013F420_playState.unk1C = 300;
}
