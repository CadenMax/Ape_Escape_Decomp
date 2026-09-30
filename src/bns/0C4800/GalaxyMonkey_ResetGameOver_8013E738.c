#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
} UnkStruct8013FD98;

extern UnkStruct8013FD98 D_8013FD98_gameOverState;

void GalaxyMonkey_ResetGameOver_8013E738(void) {
    D_8013FD98_gameOverState.unk0 = 0;
    D_8013FD98_gameOverState.unk4 = -1;
    D_8013FD98_gameOverState.unk2 = 0;
}
