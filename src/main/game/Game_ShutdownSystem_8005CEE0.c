#include "ctx.h"

void Game_ShutdownSystem_8005CEE0(void) {
    func_800286EC(0);
    Sound_Shutdown_80087334();
    Card_Shutdown_80010B1C();
    func_80014364(0xF2000000);
    func_80014364(0xF2000001);
    func_80014364(0xF2000002);
    func_80014364(0xF2000003);
    func_80028370(3);
    func_8002B4E0();
    func_8002E844();
}
