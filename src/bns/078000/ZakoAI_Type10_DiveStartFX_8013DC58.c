#include "ctx.h"
#include "zako.h"

typedef struct SubStruct8013DC58 {
    u8 unk00[0x18];
} SubStruct8013DC58;

extern u8 D_801413F0_diveStartRing[];
extern void Effect_SpawnRings_800702E4(s32 arg0, u8 *arg1, s32 arg2, s32 arg3, SubStruct8013DC58 *arg4);

void ZakoAI_Type10_DiveStartFX_8013DC58(Zako *arg0) {
    s32 temp;
    SubStruct8013DC58 *sub;

    temp = arg0->attach1;
    sub = (SubStruct8013DC58 *)&arg0->dir;
    Effect_SpawnRings_800702E4(temp, D_801413F0_diveStartRing, 1, 0, sub);
}
