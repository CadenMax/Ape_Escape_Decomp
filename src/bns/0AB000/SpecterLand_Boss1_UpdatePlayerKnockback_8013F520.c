#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad0[0x1A];
    s16 unk1A;
    u16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 pad22[0xA];
    SVECTOR unk2C;
} Unk1408C0;

extern Player D_800EC2A0_player;
extern SVECTOR D_801408EC_zapPoint;
extern u16 D_800AE9D0_rand1;

extern void SpecterLand_Boss1_SpawnZap_8013E500(SVECTOR *, SVECTOR *, s32, s32, s32);

void SpecterLand_Boss1_UpdatePlayerKnockback_8013F520(void) {
    SVECTOR pos;
    Unk1408C0 *p;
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
    p = (Unk1408C0 *) ((u8 *) &D_801408EC_zapPoint - 0x2C);
    timer = p->unk1A;
    u = (u16) p->unk1A;
    if (timer != 0) {
        c = u - 1;
        t = (s16) p->unk1C;
        p->unk1A = c;
        D_800EC2A0_player.moveX = t / 2;
        D_800EC2A0_player.moveZ = p->unk20;
        p->unk1C = t * 7 / 8;
        p->unk1E = p->unk1E * 7 / 8;
        p->unk20 = p->unk20 * 7 / 8;
        if ((c & 3) == 0) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            pos.vx = px + (((D_800AE9D0_rand1 >> 8) - 0x80) * 2);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            pos.vy = py - (D_800AE9D0_rand1 >> 8);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            pos.vz = pz + (((D_800AE9D0_rand1 >> 8) - 0x80) * 2);
            SpecterLand_Boss1_SpawnZap_8013E500(&pos, &D_801408EC_zapPoint, 1, 8, 0x20);
        }
    }
}
