#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

extern s32 D_80145D38_type1ECharged;

extern void ZakoAI_Type1E_Zigzag_80140398(s32 arg0, s32 arg1);
extern void Zako_AddHitSphereNear_80058240(Zako *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern void Obj_PlaySE_80055424(Zako *arg0, s32 arg1);
extern void ZakoAI_Type1E_SlamFX_801400B4(Zako *arg0, s32 arg1);
extern u8 TrickCastle_AddFx_8013D54C(s32 arg0, s32 arg1, Vec3s *arg2, Vec3s *arg3, s32 arg4);

void ZakoAI_Type1E_Attack_801403FC(Zako *arg0) {
    s32 temp_s3;
    Vec3s *temp_s1;
    Vec3s *temp_s2;

    temp_s2 = (Vec3s *) arg0->attach0;
    temp_s3 = arg0->animFrame - ((AnimEntry *) arg0->animTable)[arg0->anim].unk0;
    temp_s1 = (Vec3s *) arg0->attach1;
    if (D_80145D38_type1ECharged != 0) {
        ZakoAI_Type1E_Zigzag_80140398((s32) temp_s2, 0);
        ZakoAI_Type1E_Zigzag_80140398((s32) temp_s1, 0);
    }
    if ((u32) (temp_s3 - 0x30) < 0x1DU) {
        Zako_AddHitSphereNear_80058240(arg0, 0xFA, (temp_s2->x + temp_s1->x) >> 1, (temp_s2->y + temp_s1->y) >> 1, (temp_s2->z + temp_s1->z) >> 1, 1, 0x203);
        if (temp_s3 == 0x37) {
            Obj_PlaySE_80055424(arg0, 0x1A);
        }
        if (temp_s3 == 0x41) {
            ZakoAI_Type1E_SlamFX_801400B4(arg0, D_80145D38_type1ECharged);
        }
        arg0->unkDE = TrickCastle_AddFx_8013D54C(0, arg0->slot, temp_s2, temp_s1, arg0->unkDE);
    }
}
