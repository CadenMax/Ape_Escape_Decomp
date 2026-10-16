#include "ctx.h"
#include "zako.h"

typedef struct Unk88 {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Unk88;

extern u32 D_8014117C_type38LandRings;

extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Effect_SpawnRings_800702E4(void *, void *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type38_LandEffect_8013E8FC(Zako *z) {
    s16 pos[3];

    if (z->anim == 3) {
        if (z->animFrame == ((Unk88 *)z->animTable)[z->anim].start + 0x1F) {
            pos[0] = z->posX;
            pos[1] = Zako_GetGroundY_80056C78(z, 0, 0, 0);
            pos[2] = z->posZ;
            Effect_SpawnRings_800702E4(pos, &D_8014117C_type38LandRings, 1, 0, 0);
            Obj_PlaySE_80055424(z, 0x4B);
        }
    }
}
