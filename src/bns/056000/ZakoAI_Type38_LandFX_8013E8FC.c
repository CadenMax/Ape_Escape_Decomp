#include "ctx.h"
#include "zako.h"

typedef struct Unk88 {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
} Unk88;

extern u32 D_8014117C_type38LandRings;

extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Effect_SpawnRings_800702E4(void *, void *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type38_LandFX_8013E8FC(Zako *arg0) {
    s16 sp18[3];

    if (arg0->anim == 3) {
        if (arg0->animFrame == ((Unk88 *)arg0->animTable)[arg0->anim].unk0 + 0x1F) {
            sp18[0] = arg0->posX;
            sp18[1] = Zako_GetGroundY_80056C78(arg0, 0, 0, 0);
            sp18[2] = arg0->posZ;
            Effect_SpawnRings_800702E4(sp18, &D_8014117C_type38LandRings, 1, 0, 0);
            Obj_PlaySE_80055424(arg0, 0x4B);
        }
    }
}
