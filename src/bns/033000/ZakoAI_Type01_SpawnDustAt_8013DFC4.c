#include "ctx.h"

typedef struct Unk8013DFC4 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk8013DFC4;

extern void ZakoAI_Type01_LocalToWorld_8013DF3C(s32 arg0, Unk8013DFC4 *arg1);
extern void Effect_Spawn_80069918(s32 arg0, Unk8013DFC4 *arg1);

void ZakoAI_Type01_SpawnDustAt_8013DFC4(s32 arg0, s32 arg1, s16 arg2, s32 arg3) {
    Unk8013DFC4 sp10;
    s32 temp;

    temp = arg1 * 20;
    sp10.unk0 = arg2;
    sp10.unk2 = temp - 0x32;
    sp10.unk4 = arg3 - temp;
    ZakoAI_Type01_LocalToWorld_8013DF3C(arg0, &sp10);
    Effect_Spawn_80069918(5, &sp10);
}
