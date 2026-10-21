#include "ctx.h"
#include "player.h"

typedef struct Thing {
    char pad0[0x24];
    u16 posX;                           // 0x24 Zako.posX (low half)
    u16 unk26;
    u16 posY;                           // 0x28 Zako.posY (low half)
    u16 unk2A;
    u16 posZ;                           // 0x2C Zako.posZ (low half)
    char pad2E[0x60 - 0x2E];
    s16 dirX;                           // 0x60 Zako.dir.vx
    s16 unk62;
    s16 dirZ;                           // 0x64 Zako.dir.vz
} Thing;

extern s8 D_800E78AC_zakoValue2;
extern Player D_800EC2A0_player;

extern void VectorNormalSS(SVECTOR *a, SVECTOR *b);
extern void EnemyShot_Spawn_80059324(SVECTOR *a, Thing *b, s32 c, SVECTOR *d);

void ZakoAI_Type06_ShootAtPlayer_8014105C(Thing *z, s32 yOfs, s32 fwd) {
    SVECTOR pos;
    SVECTOR dir;
    SVECTOR *p;
    s32 speed;
    s32 dx;
    s32 dz;

    speed = 0x20;

    if (D_800E78AC_zakoValue2 != 0) {
        speed = D_800E78AC_zakoValue2;
    }

    dir.vx = D_800EC2A0_player.posX - z->posX;
    p = &dir;
    dir.vy = yOfs + (D_800EC2A0_player.posY - (z->posY + 0x80));
    dir.vz = D_800EC2A0_player.posZ - z->posZ;
    VectorNormalSS(p, p);
    dir.vx = dir.vx / speed;
    dir.vy = dir.vy / speed;
    dir.vz = dir.vz / speed;
    dx = z->dirX * (s16)fwd;
    dz = z->dirZ * (s16)fwd;
    pos.vx = z->posX + (dx >> 12);
    pos.vy = z->posY - yOfs;
    pos.vz = z->posZ + (dz >> 12);
    EnemyShot_Spawn_80059324(&pos, z, 2, p);
}
