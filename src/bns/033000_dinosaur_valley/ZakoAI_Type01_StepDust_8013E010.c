#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type01_SpawnDustAt_8013DFC4(Zako *arg0, s32 arg1, s32 arg2, s32 arg3);

void ZakoAI_Type01_StepDust_8013E010(Zako *z) {
    u8 mode;
    s32 diff;
    u32 step;

    mode = z->anim;
    diff = z->animFrame - z->animTable[mode * 2];

    switch (mode) {
    case 1:
        step = diff - 4;
        if (step < 5U) {
            ZakoAI_Type01_SpawnDustAt_8013DFC4(z, step, 0xBE, -0x6E);
            ZakoAI_Type01_SpawnDustAt_8013DFC4(z, step, -0xBE, 0xE6);
        } else {
            step = diff - 0x11;
            if (step < 5U) {
                ZakoAI_Type01_SpawnDustAt_8013DFC4(z, step, -0xBE, -0x6E);
                ZakoAI_Type01_SpawnDustAt_8013DFC4(z, step, 0xBE, 0xE6);
            }
        }
        break;
    case 2:
        step = diff - 0x46;
        if (step < 5U) {
            ZakoAI_Type01_SpawnDustAt_8013DFC4(z, step, -0xBE, 0xE6);
            ZakoAI_Type01_SpawnDustAt_8013DFC4(z, step, 0xBE, 0xE6);
        }
        break;
    case 4:
        ZakoAI_Type01_SpawnDustAt_8013DFC4(z, 0, -0xBE, 0xE6);
        ZakoAI_Type01_SpawnDustAt_8013DFC4(z, 0, 0xBE, 0xE6);
        ZakoAI_Type01_SpawnDustAt_8013DFC4(z, 0, -0xBE, -0x6E);
        ZakoAI_Type01_SpawnDustAt_8013DFC4(z, 0, 0xBE, -0x6E);
        break;
    }
}
