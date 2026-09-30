#include "ctx.h"

extern void Effect_SpawnZigzag_80070BD0(s32 a, s32 b, s32 c, s32 d);

void ZakoAI_Type1E_Zigzag_80140398(s32 arg0, s32 arg1) {
    Effect_SpawnZigzag_80070BD0(arg0, 0, 0, arg1 + 0xFA);
}
