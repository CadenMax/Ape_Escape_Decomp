#include "ctx.h"
#include "zako.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern u8 D_8014416C_fireRing[];

extern void VectorNormalSS(SVECTOR *a, SVECTOR *b);
extern void EnemyShot_Spawn_80059324(void *a, Zako *b, int c, SVECTOR *d);
extern void Effect_SpawnRings_800702E4(void *a, u8 *b, int c, int d, void *e);
extern void Obj_PlaySE_80055424(Zako *a, int b);

void ZakoAI_Type08_Fire_80140598(Zako *self) {
    SVECTOR dir;
    int x;
    int y;
    int z;
    int dy;
    void *vel;

    dir.vx = D_800EC2A0_player.posX - self->posX;
    dy = (u16)self->posY;
    dir.vy = D_800EC2A0_player.posY - dy - 0x34;
    dir.vz = D_800EC2A0_player.posZ - self->posZ;
    VectorNormalSS(&dir, &dir);
    x = dir.vx;
    if (x < 0) {
        x += 0xF;
    }

    y = dir.vy;
    dir.vx = x >> 4;

    if (y < 0) {
        y += 0xF;
    }

    z = dir.vz;
    dir.vy = y >> 4;

    if (z < 0) {
        z += 0xF;
    }

    vel = &self->velX;
    dir.vz = z >> 4;
    EnemyShot_Spawn_80059324(vel, self, 2, &dir);
    Effect_SpawnRings_800702E4(vel, D_8014416C_fireRing, 1, 0, &self->dir);
    Obj_PlaySE_80055424(self, 0xA0);
}
