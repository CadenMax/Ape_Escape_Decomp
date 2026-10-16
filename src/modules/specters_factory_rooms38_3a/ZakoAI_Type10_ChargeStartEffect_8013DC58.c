#include "ctx.h"
#include "zako.h"

typedef struct SubStruct8013DC58 {
    u8 unk00[0x18];
} SubStruct8013DC58;

extern u8 D_801413F0_chargeStartRing[];
extern void Effect_SpawnRings_800702E4(s32 arg0, u8 *arg1, s32 arg2, s32 arg3, SubStruct8013DC58 *arg4);

void ZakoAI_Type10_ChargeStartEffect_8013DC58(Zako *z) {
    s32 pos;
    SubStruct8013DC58 *dir;

    pos = z->attach1;
    dir = (SubStruct8013DC58 *)&z->dir;
    Effect_SpawnRings_800702E4(pos, D_801413F0_chargeStartRing, 1, 0, dir);
}
