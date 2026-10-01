#include "ctx.h"
#include "zako.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern s32 D_800EC2C8_playerPosY;
extern void ZakoAI_Type16_SpawnShot_8013D8F8(s32, Vec3s *, Vec3s *);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type16_ThrowShot_8013DE84(Zako *e) {
    Vec3s a;
    Vec3s b;

    if (e->unk8F < 3) {
        a.x = e->posX;
        a.y = e->posY - 0x82;
        a.z = e->posZ;
        b.x = (e->dir.vx * 5) >> 8;
        b.y = (D_800EC2C8_playerPosY - e->posY) / 20;
        b.z = (e->dir.vz * 5) >> 8;
        ZakoAI_Type16_SpawnShot_8013D8F8(e->slot, &a, &b);
        e->unk8F++;
        Obj_PlaySE_80055424(e, 0xB2);
    }
}
