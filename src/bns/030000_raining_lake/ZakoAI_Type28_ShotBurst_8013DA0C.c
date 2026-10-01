#include "ctx.h"

extern void Effect_Spawn_80069918(int, void *);

typedef struct Unk8013DA0C {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Unk8013DA0C;

void ZakoAI_Type28_ShotBurst_8013DA0C(Unk8013DA0C *shot) {
    u16 pos[4];
    s32 i;

    pos[0] = shot->unk0;
    pos[1] = shot->unk2;
    i = 0;
    pos[2] = shot->unk4;
    do {
        Effect_Spawn_80069918(0xA, pos);
        if (i & 1) {
            Effect_Spawn_80069918(0x16, pos);
        }
        i += 1;
    } while (i < 0x10);
    Effect_Spawn_80069918(5, pos);
    Effect_Spawn_80069918(0x108, pos);
}
