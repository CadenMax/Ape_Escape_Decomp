#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct AnimEntry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} AnimEntry;

extern s32 D_80145D38_type1ECharged;

extern void ZakoAI_Type1E_Zigzag_80140398(s32 arg0, s32 arg1);
extern void Zako_AddHitSphereNear_80058240(Zako *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern void Obj_PlaySE_80055424(Zako *arg0, s32 arg1);
extern void ZakoAI_Type1E_SlamEffect_801400B4(Zako *arg0, s32 arg1);
extern u8 TrickCastle_AddEffect_8013D54C(s32 arg0, s32 arg1, Vec3s *arg2, Vec3s *arg3, s32 arg4);

void ZakoAI_Type1E_Attack_801403FC(Zako *self) {
    s32 frame;
    Vec3s *p1;
    Vec3s *p0;

    p0 = (Vec3s *) self->attach0;
    frame = self->animFrame - ((AnimEntry *) self->animTable)[self->anim].start;
    p1 = (Vec3s *) self->attach1;

    if (D_80145D38_type1ECharged != 0) {
        ZakoAI_Type1E_Zigzag_80140398((s32) p0, 0);
        ZakoAI_Type1E_Zigzag_80140398((s32) p1, 0);
    }

    if ((u32) (frame - 0x30) < 0x1DU) {
        Zako_AddHitSphereNear_80058240(self, 0xFA, (p0->x + p1->x) >> 1, (p0->y + p1->y) >> 1, (p0->z + p1->z) >> 1, 1, 0x203);

        if (frame == 0x37) {
            Obj_PlaySE_80055424(self, 0x1A);
        }

        if (frame == 0x41) {
            ZakoAI_Type1E_SlamEffect_801400B4(self, D_80145D38_type1ECharged);
        }

        self->unkDE = TrickCastle_AddEffect_8013D54C(0, self->slot, p0, p1, self->unkDE);
    }
}
