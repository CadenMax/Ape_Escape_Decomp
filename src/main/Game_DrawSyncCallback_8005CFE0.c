#include "ctx.h"

extern int func_8002E540(int a0);
extern int D_800B4E20_drawSyncTime;

void Game_DrawSyncCallback_8005CFE0(void) {
    int *p = &D_800B4E20_drawSyncTime;
    *p = func_8002E540(1);
}
