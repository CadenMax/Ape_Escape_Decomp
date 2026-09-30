#include "ctx.h"

extern void Effect_Spawn_80069918(int, short *);

typedef struct Unk8013D9CC {
    short unk0;
    short unk2;
    short unk4;
} Unk8013D9CC;

void ZakoAI_Type28_ShotTrail_8013D9CC(Unk8013D9CC *arg0) {
    short sp[3];

    sp[0] = arg0->unk0;
    sp[1] = arg0->unk2;
    sp[2] = arg0->unk4;
    Effect_Spawn_80069918(4, sp);
}
