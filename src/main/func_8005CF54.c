#include "ctx.h"
#include "game.h"

extern void func_8005DE24(void);
extern s32 func_8005DDD0(void);
extern void func_8001300C(void);
extern void func_8009BB70(void);
extern void Sound_ClearFrameSE_80088650(void);
extern Game D_800EC410;
extern s32 D_800A8B38_demoPlaying;

void func_8005CF54(void) {
    u32 temp_v0;

    func_8005DE24();
    if (func_8005DDD0() != 0) {
        temp_v0 = D_800EC410.stageClock + 1;
        D_800EC410.stageClock = temp_v0;
        if (temp_v0 > 0x493DF) {
            D_800EC410.stageClock = 0x493DF;
        }
    }
    if (D_800A8B38_demoPlaying == 0) {
        func_8001300C();
    }
    func_8009BB70();
    Sound_ClearFrameSE_80088650();
}
