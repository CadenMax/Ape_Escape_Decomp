#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Struct8013D9CC;

extern void Effect_Spawn_80069918(int, Struct8013D9CC *);

void ZakoAI_Type42_ShotBurst_8013D9CC(Struct8013D9CC *arg0) {
    Struct8013D9CC sp10;

    sp10.unk0 = arg0->unk0;
    sp10.unk2 = arg0->unk2;
    sp10.unk4 = arg0->unk4;
    Effect_Spawn_80069918(0x102, &sp10);
}
