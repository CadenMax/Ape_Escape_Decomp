#include "ctx.h"
#include "zako.h"

typedef struct SubStruct8013DB7C {
    s32 unk00;
} SubStruct8013DB7C;

extern u8 D_80141AA4_chargeStartRing[];

extern void Effect_SpawnRings_800702E4(void *arg0, u8 *arg1, s32 arg2, s32 arg3, SubStruct8013DB7C *arg4);

void ZakoAI_Type10_ChargeStartEffect_8013DB7C(Zako *z) {
    void *pos = (void *)z->attach1;
    Effect_SpawnRings_800702E4(pos, D_80141AA4_chargeStartRing, 1, 0, (SubStruct8013DB7C *)&z->dir);
}
