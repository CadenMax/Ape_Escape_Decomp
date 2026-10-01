#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern void ZakoAI_Type04_AddHitSphereRaised_8013D208(Zako *, s32);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Zako_AddHitSphere_8005815C(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type04_AttackHit_8013D468(Zako *z) {
    s32 angle;
    u16 base;

    base = z->animTable[z->anim * 2];
    if ((s32) z->animFrame < (s32) (base + 0x2C)) {
        ZakoAI_Type04_AddHitSphereRaised_8013D208(z, 300);
        return;
    }
    if (z->animFrame == base + 0x2D) {
        angle = Math_AngleXZ_80046360(z->dir.vx, z->dir.vz);
        angle = (angle + 0x1638) % 4096;
        Zako_AddHitSphere_8005815C(z, 300,
                      (s16) (D_800EC2A0_player.posX - ((func_8002FC40(angle) * 100) >> 12)),
                      (s16) (D_800EC2A0_player.posY + 100),
                      (s16) (D_800EC2A0_player.posZ - ((func_8002FB70(angle) * 100) >> 12)),
                      0, 0x100);
    }
}
