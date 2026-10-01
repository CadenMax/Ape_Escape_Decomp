#include "ctx.h"
#include "zako.h"

extern s32 D_801438A0_nextBodyBox;
extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void DextersIsland_AddBodyBox_8013EF98(Zako *, s32);
extern void Target_Add_8007CDE8(s32);
extern void ZakoAI_Type2C_RandomizeFacing_8013F010(Zako *);

void ZakoAI_Type2C_Init_8013F1D0(Zako *z) {
    z->turnSpeed = 0x16;
    z->viewRadius = -0xAF0;
    z->homeY = z->homeY - 0x28A;
    z->shadowSize = 0;
    z->velY = 0;
    if (z->type == 0x2C) {
        z->life = 0xC;
        z->size = 0xF;
        z->state = 1;
        z->posY = z->homeY;
    } else {
        z->life = 4;
        z->size = 0;
        z->state = 6;
        z->posY = z->homeY - 0xC30;
    }
    z->anim = 0;
    z->animFrame = *z->animTable;
    z->flags.w = z->flags.w | 0x2000;
    z->attach0 = Zako_AllocAttachPoint_80057160(z, 0xB, -1);
    DextersIsland_AddBodyBox_8013EF98(z, D_801438A0_nextBodyBox);
    D_801438A0_nextBodyBox += 1;
    Target_Add_8007CDE8(z->attach0);
    ZakoAI_Type2C_RandomizeFacing_8013F010(z);
    z->scaleX = 0;
}
