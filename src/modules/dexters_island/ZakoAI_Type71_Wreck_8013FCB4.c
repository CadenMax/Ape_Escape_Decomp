#include "ctx.h"
#include "zako.h"

extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void Collision_Remove_80072078(s32);
extern void Target_Remove_8007CE24(void *);
extern u8 D_801438A8_type71Target;

void ZakoAI_Type71_Wreck_8013FCB4(Zako *z) {
    Zako_SetTypeModel_80052058(z, 0x82);
    Collision_Remove_80072078(z->hit[0]);
    Target_Remove_8007CE24(&D_801438A8_type71Target);
    z->state = 6;
    z->velY = 0;
}
