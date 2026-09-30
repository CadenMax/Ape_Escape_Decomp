#include "ctx.h"
#include "game.h"

extern void Gfx_VSyncFlip_8005DE24(void);
extern s32 StageClock_Tick_8005DDD0(void);
extern void Pad_ReadSticks_8001300C(void);
extern void Snd_Tick_8009BB70(void);
extern void Sound_ClearFrameSE_80088650(void);
extern Game D_800EC410_game;
extern s32 D_800A8B38_demoPlaying;

void Game_VSyncCallback_8005CF54(void) {
    u32 temp_v0;

    Gfx_VSyncFlip_8005DE24();
    if (StageClock_Tick_8005DDD0() != 0) {
        temp_v0 = D_800EC410_game.stageClock + 1;
        D_800EC410_game.stageClock = temp_v0;
        if (temp_v0 > 0x493DF) {
            D_800EC410_game.stageClock = 0x493DF;
        }
    }
    if (D_800A8B38_demoPlaying == 0) {
        Pad_ReadSticks_8001300C();
    }
    Snd_Tick_8009BB70();
    Sound_ClearFrameSE_80088650();
}
