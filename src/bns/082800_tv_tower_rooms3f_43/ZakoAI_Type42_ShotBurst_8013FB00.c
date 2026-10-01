#include "ctx.h"

typedef struct Unk8013FB00 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Unk8013FB00;

extern void Effect_Spawn_80069918(int, u16 *);

void ZakoAI_Type42_ShotBurst_8013FB00(Unk8013FB00 *shot) {
    u16 pos[3];

    pos[0] = shot->unk0;
    pos[1] = shot->unk2;
    pos[2] = shot->unk4;
    Effect_Spawn_80069918(0x102, pos);
}
