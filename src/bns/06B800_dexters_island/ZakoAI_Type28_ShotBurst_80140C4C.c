#include "ctx.h"

typedef struct Unk80140C4C {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Unk80140C4C;

extern void Effect_Spawn_80069918(s32, u16 *);

void ZakoAI_Type28_ShotBurst_80140C4C(Unk80140C4C *shot) {
    u16 pos[3];
    s32 i;

    i = 0;
    do {
        i += 1;
        pos[0] = shot->unk0;
        pos[1] = shot->unk2;
        pos[2] = shot->unk4;
        Effect_Spawn_80069918(0xA, pos);
    } while (i < 0x20);
}
