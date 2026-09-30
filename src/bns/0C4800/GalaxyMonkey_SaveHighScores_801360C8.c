#include "ctx.h"
#include "galaxymonkey.h"

extern s32 *D_8013FDA0_highScores;
extern GalaxyPlayState D_8013F420_playState;

void GalaxyMonkey_SaveHighScores_801360C8(void) {
    D_8013FDA0_highScores[1] = D_8013F420_playState.hiNormal;
    D_8013FDA0_highScores[2] = D_8013F420_playState.hiTimeAttack;
}
