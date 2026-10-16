#include "ctx.h"
#include "zako.h"

typedef struct Unk88Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Unk88Entry;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Effect_SpawnRings_800702E4(Vec3s *, void *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern u8 D_80141850_type38LandRings[];

void ZakoAI_Type38_LandEffect_8013D144(Zako *z) {
    Vec3s pos;

    if (z->anim == 3 && z->animFrame == ((Unk88Entry *)z->animTable)[z->anim].start + 0x1F) {
        pos.x = z->posX;
        pos.y = Zako_GetGroundY_80056C78(z, 0, 0, 0);
        pos.z = z->posZ;
        Effect_SpawnRings_800702E4(&pos, D_80141850_type38LandRings, 1, 0, 0);
        Obj_PlaySE_80055424(z, 0x4B);
    }
}
