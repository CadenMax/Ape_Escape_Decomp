#include "ctx.h"

typedef struct Unk8013DFC4 {
    s16 x;                              // puff position x (local, then world)
    s16 y;                              // y
    s16 z;                              // z
} Unk8013DFC4;

extern void ZakoAI_Type01_LocalToWorld_8013DF3C(s32 arg0, Unk8013DFC4 *arg1);
extern void Effect_Spawn_80069918(s32 arg0, Unk8013DFC4 *arg1);

void ZakoAI_Type01_SpawnPuffAt_8013DFC4(s32 z, s32 step, s16 offX, s32 offZ) {
    Unk8013DFC4 pos;
    s32 temp;

    temp = step * 20;
    pos.x = offX;
    pos.y = temp - 0x32;
    pos.z = offZ - temp;
    ZakoAI_Type01_LocalToWorld_8013DF3C(z, &pos);
    Effect_Spawn_80069918(5, &pos);
}
