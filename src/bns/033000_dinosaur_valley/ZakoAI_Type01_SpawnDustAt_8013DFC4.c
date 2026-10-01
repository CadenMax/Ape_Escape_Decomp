#include "ctx.h"

typedef struct Unk8013DFC4 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk8013DFC4;

extern void ZakoAI_Type01_LocalToWorld_8013DF3C(s32 arg0, Unk8013DFC4 *arg1);
extern void Effect_Spawn_80069918(s32 arg0, Unk8013DFC4 *arg1);

void ZakoAI_Type01_SpawnDustAt_8013DFC4(s32 z, s32 step, s16 offX, s32 offZ) {
    Unk8013DFC4 pos;
    s32 temp;

    temp = step * 20;
    pos.unk0 = offX;
    pos.unk2 = temp - 0x32;
    pos.unk4 = offZ - temp;
    ZakoAI_Type01_LocalToWorld_8013DF3C(z, &pos);
    Effect_Spawn_80069918(5, &pos);
}
