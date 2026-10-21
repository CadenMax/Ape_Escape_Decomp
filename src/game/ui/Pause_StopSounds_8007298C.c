#include "ctx.h"
#include "game.h"

typedef struct {
    s16 loopSE;                         // Sound_PlayLooped handle of the engine loop
    s16 playing;                        // 1 while the engine loop plays
} Struct800B21B0;

extern Struct800B21B0 D_800B21B0_rcCarEngineSe;
extern Struct800B21B0 D_800B21B4_tankEngineSe;
extern Game D_800EC410_game;

extern void Sound_StopSE_80088144(s32, s16);
extern void func_8013FB20(s32);
extern void Sound_SetLoopsAudible_80086860(s32);

s32 Pause_StopSounds_8007298C(void) {
    if (D_800B21B0_rcCarEngineSe.playing != 0) {
        Sound_StopSE_80088144(0x16, D_800B21B0_rcCarEngineSe.loopSE);
        D_800B21B0_rcCarEngineSe.playing = 0;
    }

    if (D_800B21B4_tankEngineSe.playing != 0) {
        Sound_StopSE_80088144(0xAD, D_800B21B4_tankEngineSe.loopSE);
        D_800B21B4_tankEngineSe.playing = 0;
    }

    if (D_800EC410_game.stage == 0x1B) {
        func_8013FB20(0);
    }

    Sound_SetLoopsAudible_80086860(0);
    return 0;
}
