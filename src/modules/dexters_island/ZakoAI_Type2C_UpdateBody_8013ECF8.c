#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Vec3i {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

typedef struct SubB4 {
    s32 x;
    s32 y;
    s32 z;
    s32 unk0C[5];
    s16 radius;                         // 0x20 CollisionShape.radius
    s16 height;                         // 0x22 CollisionShape.height
} SubB4;

extern u8 D_800E78A5_zakoAreaDisp;
extern void Zako_AddHitSphere_8005815C(Zako *, s32, s32, s32, s32, s32, s32);
extern void DextersIsland_DrawShadow_8013EC9C(SubB4 *, s32);
extern void Zako_DebugDrawBox_800590EC(Vec3i *, s32, s32);

void ZakoAI_Type2C_UpdateBody_8013ECF8(Zako *z) {
    Vec3i center;
    Vec3s *pos;
    SubB4 *out;
    s32 cur;
    s32 start;

    pos = (Vec3s *)z->attach0;
    out = (SubB4 *)z->hit[0];
    out->x = pos->x;
    out->y = pos->y + 0x19;
    out->z = pos->z;
    if (z->state == 2 && !((z->flags.w >> 2) & 1)) {
        start = z->animTable[z->anim * 2];
        cur = z->animFrame;
        if (start + 0x10 < cur && cur < start + 0x16) {
            Zako_AddHitSphere_8005815C(z, 0xC8, pos->x, pos->y, pos->z, 1, 0x203);
        }
    }

    DextersIsland_DrawShadow_8013EC9C(out, 0xB4);

    if (D_800E78A5_zakoAreaDisp >= 2) {
        center.x = out->x;
        center.y = out->y;
        center.z = out->z;
        Zako_DebugDrawBox_800590EC(&center, out->radius, out->height);
    }
}
