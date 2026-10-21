#include "ctx.h"
#include "room53boss.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern SVECTOR D_801408EC_zapPoint;
extern u16 D_800AE9D0_rand1;

extern void SpecterLand_Room53Boss_SpawnZap_8013E500(SVECTOR *, SVECTOR *, s32, s32, s32);

void SpecterLand_Room53Boss_UpdatePlayerKnockback_8013F520(void) {
    SVECTOR pos;
    Room53BossCtl *p;
    s32 c;
    s32 t;
    s16 timer;
    u16 u;
    s16 px;
    s16 py;
    s16 pz;

    px = D_800EC2A0_player.posX;
    py = D_800EC2A0_player.posY;
    pz = D_800EC2A0_player.posZ;
    D_801408EC_zapPoint.vx = px;
    D_801408EC_zapPoint.vy = py - 0x80;
    D_801408EC_zapPoint.vz = pz;
    p = (Room53BossCtl *) ((u8 *) &D_801408EC_zapPoint - 0x2C);
    timer = p->knockTimer;
    u = (u16) p->knockTimer;

    if (timer != 0) {
        c = u - 1;
        t = (s16) p->knockX;
        p->knockTimer = c;
        D_800EC2A0_player.moveX = t / 2;
        D_800EC2A0_player.moveZ = p->knockZ;
        p->knockX = t * 7 / 8;
        p->knockY = p->knockY * 7 / 8;
        p->knockZ = p->knockZ * 7 / 8;

        if ((c & 3) == 0) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            pos.vx = px + (((D_800AE9D0_rand1 >> 8) - 0x80) * 2);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            pos.vy = py - (D_800AE9D0_rand1 >> 8);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            pos.vz = pz + (((D_800AE9D0_rand1 >> 8) - 0x80) * 2);
            SpecterLand_Room53Boss_SpawnZap_8013E500(&pos, &D_801408EC_zapPoint, 1, 8, 0x20);
        }
    }
}
