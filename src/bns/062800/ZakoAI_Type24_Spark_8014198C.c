#include "ctx.h"
#include "zako.h"

extern u8 D_80145D40_pylonPoints[];
extern void Effect_SpawnZigzag_80070BD0(u8 *, s32, s32, s32);

void ZakoAI_Type24_Spark_8014198C(Zako *arg0) {
    if (((arg0->flags.w >> 2) & 1) == 0) {
        Effect_SpawnZigzag_80070BD0(&D_80145D40_pylonPoints[arg0->unk8F * 0x10], 0, 0, 100);
    }
}
