#include "ctx.h"

extern void Effect_SpawnZigzag_80070BD0(s32 a, s32 b, s32 c, s32 d);

void ZakoAI_Type1E_Zigzag_80140398(s32 obj, s32 scaleAdd) {
    Effect_SpawnZigzag_80070BD0(obj, 0, 0, scaleAdd + 0xFA);
}
