#include "ctx.h"

extern int VSync(int a0);
extern int D_800B4E20_drawSyncTime;

void Game_DrawSyncCallback_8005CFE0(void) {
    int *p = &D_800B4E20_drawSyncTime;
    *p = VSync(1);
}
