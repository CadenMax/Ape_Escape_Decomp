#include "ctx.h"
#include "zako.h"

extern s32 D_801438A0_nextBodyBox;
extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void DextersIsland_AddBodyBox_8013EF98(Zako *, s32);
extern void Target_Add_8007CDE8(s32);
extern void ZakoAI_Type2C_RandomizeFacing_8013F010(Zako *);

void ZakoAI_Type2C_Init_8013F1D0(Zako *arg0) {
    arg0->turnSpeed = 0x16;
    arg0->viewRadius = -0xAF0;
    arg0->homeY = arg0->homeY - 0x28A;
    arg0->shadowSize = 0;
    arg0->velY = 0;
    if (arg0->type == 0x2C) {
        arg0->life = 0xC;
        arg0->size = 0xF;
        arg0->state = 1;
        arg0->posY = arg0->homeY;
    } else {
        arg0->life = 4;
        arg0->size = 0;
        arg0->state = 6;
        arg0->posY = arg0->homeY - 0xC30;
    }
    arg0->anim = 0;
    arg0->animFrame = *arg0->animTable;
    arg0->flags.w = arg0->flags.w | 0x2000;
    arg0->attach0 = Zako_AllocAttachPoint_80057160(arg0, 0xB, -1);
    DextersIsland_AddBodyBox_8013EF98(arg0, D_801438A0_nextBodyBox);
    D_801438A0_nextBodyBox += 1;
    Target_Add_8007CDE8(arg0->attach0);
    ZakoAI_Type2C_RandomizeFacing_8013F010(arg0);
    arg0->scaleX = 0;
}
