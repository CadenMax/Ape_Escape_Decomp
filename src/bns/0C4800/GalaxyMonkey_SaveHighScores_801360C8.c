#include "ctx.h"

typedef struct Dest {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Dest;

typedef struct Src {
    u8 pad[0x2C];
    s32 unk2C;
    s32 unk30;
} Src;

extern Dest *D_8013FDA0_highScores;
extern Src D_8013F420_playState;

void GalaxyMonkey_SaveHighScores_801360C8(void) {
    D_8013FDA0_highScores->unk4 = D_8013F420_playState.unk2C;
    D_8013FDA0_highScores->unk8 = D_8013F420_playState.unk30;
}
