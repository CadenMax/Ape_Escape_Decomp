#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
} UnkStruct8013FD98;

extern UnkStruct8013FD98 D_8013FD98;

void GalaxyMonkey_ResetGameOver_8013E738(void) {
    D_8013FD98.unk0 = 0;
    D_8013FD98.unk4 = -1;
    D_8013FD98.unk2 = 0;
}
