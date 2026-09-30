#include "ctx.h"

// // Updates and draws those pools each frame (Effect_UpdateDebris_800713D0, func_8006FF48, Effect_UpdateZigzags_80070DF4, func_8006DB58, func_8006EE9C, func_8006E220, Effect_UpdateChunks_800705C0, func_8006C734, func_8006D608, func_8006B860). Called by Game_InGame and several BNS mains.
void func_8006AA58(void) {
    Effect_UpdateDebris_800713D0();
    func_8006FF48();
    Effect_UpdateZigzags_80070DF4();
    func_8006DB58();
    func_8006EE9C();
    func_8006E220();
    Effect_UpdateChunks_800705C0();
    func_8006C734();
    func_8006D608();
    func_8006B860();
}
