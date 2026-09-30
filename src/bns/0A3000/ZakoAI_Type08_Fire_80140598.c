#include "ctx.h"
#include "zako.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern u8 D_8014416C_fireRing[];

extern void func_80030200(SVECTOR *a, SVECTOR *b);
extern void Weapon_Spawn_80059324(void *a, Zako *b, int c, SVECTOR *d);
extern void Effect_SpawnRings_800702E4(void *a, u8 *b, int c, int d, void *e);
extern void Obj_PlaySE_80055424(Zako *a, int b);

void ZakoAI_Type08_Fire_80140598(Zako *arg0) {
    SVECTOR sp18;
    int x;
    int y;
    int z;
    int dy;
    void *temp_s0;

    sp18.vx = D_800EC2A0_player.posX - arg0->posX;
    dy = (u16)arg0->posY;
    sp18.vy = D_800EC2A0_player.posY - dy - 0x34;
    sp18.vz = D_800EC2A0_player.posZ - arg0->posZ;
    func_80030200(&sp18, &sp18);
    x = sp18.vx;
    if (x < 0) {
        x += 0xF;
    }
    y = sp18.vy;
    sp18.vx = x >> 4;
    if (y < 0) {
        y += 0xF;
    }
    z = sp18.vz;
    sp18.vy = y >> 4;
    if (z < 0) {
        z += 0xF;
    }
    temp_s0 = &arg0->velX;
    sp18.vz = z >> 4;
    Weapon_Spawn_80059324(temp_s0, arg0, 2, &sp18);
    Effect_SpawnRings_800702E4(temp_s0, D_8014416C_fireRing, 1, 0, &arg0->dir);
    Obj_PlaySE_80055424(arg0, 0xA0);
}
