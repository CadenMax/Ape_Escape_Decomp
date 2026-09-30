#include "ctx.h"
#include "zako.h"

extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Effect_SpawnRings_800702E4(void *, void *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern u8 D_80140A74_type38LandRings[];

void ZakoAI_Type38_LandFX_8013E640(Zako *arg0) {
    s16 sp[3];

    if (arg0->anim == 3) {
        if (arg0->animFrame == *(u16 *)((u8 *)arg0->animTable + arg0->anim * 4) + 0x1F) {
            sp[0] = arg0->posX;
            sp[1] = Zako_GetGroundY_80056C78(arg0, 0, 0, 0);
            sp[2] = arg0->posZ;
            Effect_SpawnRings_800702E4(sp, D_80140A74_type38LandRings, 1, 0, 0);
            Obj_PlaySE_80055424(arg0, 0x4B);
        }
    }
}
