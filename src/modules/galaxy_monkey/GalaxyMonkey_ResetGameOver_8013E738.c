#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyGameOver D_8013FD98_gameOverState;

void GalaxyMonkey_ResetGameOver_8013E738(void) {
    D_8013FD98_gameOverState.timer = 0;
    D_8013FD98_gameOverState.loopHandle = -1;
    D_8013FD98_gameOverState.unk2 = 0;
}
