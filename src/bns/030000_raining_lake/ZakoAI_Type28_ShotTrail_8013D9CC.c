#include "ctx.h"

extern void Effect_Spawn_80069918(int, short *);

typedef struct Unk8013D9CC {
    short unk0;
    short unk2;
    short unk4;
} Unk8013D9CC;

void ZakoAI_Type28_ShotTrail_8013D9CC(Unk8013D9CC *shot) {
    short pos[3];

    pos[0] = shot->unk0;
    pos[1] = shot->unk2;
    pos[2] = shot->unk4;
    Effect_Spawn_80069918(4, pos);
}
