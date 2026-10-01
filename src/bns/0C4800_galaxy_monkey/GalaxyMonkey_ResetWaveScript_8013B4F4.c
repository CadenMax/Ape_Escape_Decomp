#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyPlayState D_8013F420_playState;
extern u8 D_8013F1C4_waveScript[];
extern u8 D_8013EF20_strLevel000[];

void GalaxyMonkey_ResetWaveScript_8013B4F4(void) {
    D_8013F420_playState.pc = (GalaxyWaveCmd *)D_8013F1C4_waveScript;
    D_8013F420_playState.spawnDirY = 0x1000;
    D_8013F420_playState.text = D_8013EF20_strLevel000;
    D_8013F420_playState.wait = 0;
    D_8013F420_playState.spawnDirX = 0;
    D_8013F420_playState.unk08 = 0;
    D_8013F420_playState.level = 0;
    D_8013F420_playState.delay = 300;
}
