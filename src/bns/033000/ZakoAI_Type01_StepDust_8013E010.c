#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type01_SpawnDustAt_8013DFC4(Zako *arg0, s32 arg1, s32 arg2, s32 arg3);

void ZakoAI_Type01_StepDust_8013E010(Zako *arg0) {
    u8 mode;
    s32 diff;
    u32 idx;

    mode = arg0->anim;
    diff = arg0->animFrame - arg0->animTable[mode * 2];

    switch (mode) {
    case 1:
        idx = diff - 4;
        if (idx < 5U) {
            ZakoAI_Type01_SpawnDustAt_8013DFC4(arg0, idx, 0xBE, -0x6E);
            ZakoAI_Type01_SpawnDustAt_8013DFC4(arg0, idx, -0xBE, 0xE6);
        } else {
            idx = diff - 0x11;
            if (idx < 5U) {
                ZakoAI_Type01_SpawnDustAt_8013DFC4(arg0, idx, -0xBE, -0x6E);
                ZakoAI_Type01_SpawnDustAt_8013DFC4(arg0, idx, 0xBE, 0xE6);
            }
        }
        break;
    case 2:
        idx = diff - 0x46;
        if (idx < 5U) {
            ZakoAI_Type01_SpawnDustAt_8013DFC4(arg0, idx, -0xBE, 0xE6);
            ZakoAI_Type01_SpawnDustAt_8013DFC4(arg0, idx, 0xBE, 0xE6);
        }
        break;
    case 4:
        ZakoAI_Type01_SpawnDustAt_8013DFC4(arg0, 0, -0xBE, 0xE6);
        ZakoAI_Type01_SpawnDustAt_8013DFC4(arg0, 0, 0xBE, 0xE6);
        ZakoAI_Type01_SpawnDustAt_8013DFC4(arg0, 0, -0xBE, -0x6E);
        ZakoAI_Type01_SpawnDustAt_8013DFC4(arg0, 0, 0xBE, -0x6E);
        break;
    }
}
