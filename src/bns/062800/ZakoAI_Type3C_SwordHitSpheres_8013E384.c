#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern s32 ZakoAI_Type3C_SwordHitResult_8013E334(void);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type3C_SwordHitSpheres_8013E384(Zako *arg0, Vec3s *arg1, Vec3s *arg2) {
    s32 flag;

    if (((s32)arg0->flags.w & 1) != (flag = 1)) {
        if (ZakoAI_Type3C_SwordHitResult_8013E334() != 0) {
            arg0->flags.w = arg0->flags.w | flag;
            return;
        }
        arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, 0xC8, arg1->x, arg1->y, arg1->z, flag, 0x203);
        arg0->hit[1] = Zako_AddHitSphereNear_80058240(arg0, 0xC8,
            (s16) ((arg1->x + arg2->x * 2) / 3),
            (s16) ((arg1->y + arg2->y * 2) / 3),
            (s16) ((arg1->z + arg2->z * 2) / 3), flag, 0x203);
    }
}
