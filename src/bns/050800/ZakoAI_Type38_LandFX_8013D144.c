#include "ctx.h"
#include "zako.h"

typedef struct Unk88Entry {
    u16 unk0;
    u16 unk2;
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

void ZakoAI_Type38_LandFX_8013D144(Zako *arg0) {
    Vec3s sp18;

    if (arg0->anim == 3 && arg0->animFrame == ((Unk88Entry *)arg0->animTable)[arg0->anim].unk0 + 0x1F) {
        sp18.x = arg0->posX;
        sp18.y = Zako_GetGroundY_80056C78(arg0, 0, 0, 0);
        sp18.z = arg0->posZ;
        Effect_SpawnRings_800702E4(&sp18, D_80141850_type38LandRings, 1, 0, 0);
        Obj_PlaySE_80055424(arg0, 0x4B);
    }
}
