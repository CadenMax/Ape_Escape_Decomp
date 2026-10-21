#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern u16 D_800AE9D0_rand1;
extern u8 D_800B1CB4_ringTemplates[];

extern void Camera_Shake_80048A20(s32);
extern void Effect_SpawnRings_800702E4(Vec3s *, u8 *, s32, s32, s32);
extern void Effect_Spawn_80069918(s32, Vec3s *);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type50_Slam_8013EEB8(Zako *obj) {
    Vec3s pos;
    s32 i;

    Camera_Shake_80048A20(0);
    pos.x = (s16)obj->posX;
    pos.y = (s16)obj->posY;
    pos.z = (s16)obj->posZ;
    Effect_SpawnRings_800702E4(&pos, D_800B1CB4_ringTemplates, 1, 4, 0);

    for (i = 0x14; i >= 0; i--) {
        pos.x = (s16)obj->posX + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) + 0xFF80);
        pos.y = (s16)obj->posY + ((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 10);
        pos.z = (s16)obj->posZ + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) + 0xFF80);
        Effect_Spawn_80069918(0x16, &pos);
    }

    Obj_PlaySE_80055424(obj, 0x51);
}
