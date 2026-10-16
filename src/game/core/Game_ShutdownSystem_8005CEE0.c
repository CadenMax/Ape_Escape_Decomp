#include "ctx.h"

void Game_ShutdownSystem_8005CEE0(void) {
    DrawSync(0);
    Sound_Shutdown_80087334();
    Card_Shutdown_80010B1C();
    StopRCnt(0xF2000000);
    StopRCnt(0xF2000001);
    StopRCnt(0xF2000002);
    StopRCnt(0xF2000003);
    ResetGraph(3);
    PadStopCom();
    StopCallback();
}
