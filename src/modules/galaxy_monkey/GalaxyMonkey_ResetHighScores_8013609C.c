#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyPlayState D_8013F420_playState;
extern s32 *D_8013FDA0_highScores;

void GalaxyMonkey_ResetHighScores_8013609C(void) {
    D_8013F420_playState.hiNormal = 50000;
    D_8013F420_playState.hiTimeAttack = 20000;
    D_8013FDA0_highScores[1] = 50000;
    D_8013FDA0_highScores[2] = 20000;
}
