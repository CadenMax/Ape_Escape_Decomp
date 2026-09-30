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
    s16 unk20;
    s16 unk22;
} SubB4;

extern u8 D_800E78A5;
extern void Zako_AddHitSphere_8005815C(Zako *, s32, s32, s32, s32, s32, s32);
extern void DextersIsland_DrawShadow_8013EC9C(SubB4 *, s32);
extern void Zako_DebugDrawBox_800590EC(Vec3i *, s32, s32);

void ZakoAI_Type2C_UpdateBody_8013ECF8(Zako *arg0) {
    Vec3i sp20;
    Vec3s *pos;
    SubB4 *out;
    s32 cur;
    s32 t;

    pos = (Vec3s *)arg0->attach0;
    out = (SubB4 *)arg0->hit[0];
    out->x = pos->x;
    out->y = pos->y + 0x19;
    out->z = pos->z;
    if (arg0->state == 2 && !((arg0->flags.w >> 2) & 1)) {
        t = arg0->animTable[arg0->anim * 2];
        cur = arg0->animFrame;
        if (t + 0x10 < cur && cur < t + 0x16) {
            Zako_AddHitSphere_8005815C(arg0, 0xC8, pos->x, pos->y, pos->z, 1, 0x203);
        }
    }
    DextersIsland_DrawShadow_8013EC9C(out, 0xB4);
    if (D_800E78A5 >= 2) {
        sp20.x = out->x;
        sp20.y = out->y;
        sp20.z = out->z;
        Zako_DebugDrawBox_800590EC(&sp20, out->unk20, out->unk22);
    }
}
