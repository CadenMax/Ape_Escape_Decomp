#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Unk8013EFE4;

extern void Effect_Spawn_80069918(s32, u16 *);

void ZakoAI_Type28_ShotBurst_8013EFE4(Unk8013EFE4 *pos) {
    u16 fxPos[3];
    s32 i;

    i = 0;
    do {
        i += 1;
        fxPos[0] = pos->unk0;
        fxPos[1] = pos->unk2;
        fxPos[2] = pos->unk4;
        Effect_Spawn_80069918(0xA, fxPos);
    } while (i < 0x20);
}
