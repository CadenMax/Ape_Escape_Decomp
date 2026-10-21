#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern s32 ZakoAI_Type3C_SwordHitResult_8013E334(void);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type3C_SwordHitSpheres_8013E384(Zako *z, Vec3s *from, Vec3s *to) {
    s32 flag;

    if (((s32)z->flags.w & 1) != (flag = 1)) {
        if (ZakoAI_Type3C_SwordHitResult_8013E334() != 0) {
            z->flags.w = z->flags.w | flag;
            return;
        }

        z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0xC8, from->x, from->y, from->z, flag, 0x203);
        z->hit[1] = Zako_AddHitSphereNear_80058240(z, 0xC8,
            (s16) ((from->x + to->x * 2) / 3),
            (s16) ((from->y + to->y * 2) / 3),
            (s16) ((from->z + to->z * 2) / 3), flag, 0x203);
    }
}
