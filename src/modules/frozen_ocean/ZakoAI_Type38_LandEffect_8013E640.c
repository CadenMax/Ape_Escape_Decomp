#include "ctx.h"
#include "zako.h"

extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Effect_SpawnRings_800702E4(void *, void *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern u8 D_80140A74_type38LandRings[];

void ZakoAI_Type38_LandEffect_8013E640(Zako *z) {
    s16 pos[3];

    if (z->anim == 3) {
        if (z->animFrame == *(u16 *)((u8 *)z->animTable + z->anim * 4) + 0x1F) {
            pos[0] = z->posX;
            pos[1] = Zako_GetGroundY_80056C78(z, 0, 0, 0);
            pos[2] = z->posZ;
            Effect_SpawnRings_800702E4(pos, D_80140A74_type38LandRings, 1, 0, 0);
            Obj_PlaySE_80055424(z, 0x4B);
        }
    }
}
