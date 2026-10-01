#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Struct8013D9CC;

extern void Effect_Spawn_80069918(int, Struct8013D9CC *);

void ZakoAI_Type42_ShotBurst_8013D9CC(Struct8013D9CC *pos) {
    Struct8013D9CC v;

    v.unk0 = pos->unk0;
    v.unk2 = pos->unk2;
    v.unk4 = pos->unk4;
    Effect_Spawn_80069918(0x102, &v);
}
