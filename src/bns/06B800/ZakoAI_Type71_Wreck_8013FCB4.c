#include "ctx.h"
#include "zako.h"

extern void Zako_LoadModel_80052058(Zako *, s32);
extern void Collision_Remove_80072078(s32);
extern void Target_Remove_8007CE24(void *);
extern u8 D_801438A8_type71Target;

void ZakoAI_Type71_Wreck_8013FCB4(Zako *arg0) {
    Zako_LoadModel_80052058(arg0, 0x82);
    Collision_Remove_80072078(arg0->hit[0]);
    Target_Remove_8007CE24(&D_801438A8_type71Target);
    arg0->state = 6;
    arg0->velY = 0;
}
