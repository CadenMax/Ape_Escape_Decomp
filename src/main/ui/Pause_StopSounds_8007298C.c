#include "ctx.h"
#include "game.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct800B21B0;

extern Struct800B21B0 D_800B21B0_rcCarEngineSe;
extern Struct800B21B0 D_800B21B4_tankEngineSe;
extern Game D_800EC410_game;

extern void Sound_StopSE_80088144(s32, s16);
extern void func_8013FB20(s32);
extern void Sound_SetLoopsAudible_80086860(s32);

s32 Pause_StopSounds_8007298C(void) {
    if (D_800B21B0_rcCarEngineSe.unk2 != 0) {
        Sound_StopSE_80088144(0x16, D_800B21B0_rcCarEngineSe.unk0);
        D_800B21B0_rcCarEngineSe.unk2 = 0;
    }
    if (D_800B21B4_tankEngineSe.unk2 != 0) {
        Sound_StopSE_80088144(0xAD, D_800B21B4_tankEngineSe.unk0);
        D_800B21B4_tankEngineSe.unk2 = 0;
    }
    if (D_800EC410_game.level == 0x1B) {
        func_8013FB20(0);
    }
    Sound_SetLoopsAudible_80086860(0);
    return 0;
}
