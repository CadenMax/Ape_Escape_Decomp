#include "ctx.h"

typedef struct Unk8013FB00 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Unk8013FB00;

extern void Effect_Spawn_80069918(int, u16 *);

void ZakoAI_Type42_ShotBurst_8013FB00(Unk8013FB00 *arg0) {
    u16 sp[3];

    sp[0] = arg0->unk0;
    sp[1] = arg0->unk2;
    sp[2] = arg0->unk4;
    Effect_Spawn_80069918(0x102, sp);
}
