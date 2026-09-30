#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern void ZakoAI_Type04_AddHitSphereRaised_8013D208(Zako *, s32);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Zako_AddHitSphere_8005815C(Zako *, s32, s32, s32, s32, s32, s32);

void ZakoAI_Type04_AttackHit_8013D468(Zako *arg0) {
    s32 ang;
    u16 base;

    base = arg0->animTable[arg0->anim * 2];
    if ((s32) arg0->animFrame < (s32) (base + 0x2C)) {
        ZakoAI_Type04_AddHitSphereRaised_8013D208(arg0, 300);
        return;
    }
    if (arg0->animFrame == base + 0x2D) {
        ang = Math_AngleXZ_80046360(arg0->dir.vx, arg0->dir.vz);
        ang = (ang + 0x1638) % 4096;
        Zako_AddHitSphere_8005815C(arg0, 300,
                      (s16) (D_800EC2A0_player.posX - ((func_8002FC40(ang) * 100) >> 12)),
                      (s16) (D_800EC2A0_player.posY + 100),
                      (s16) (D_800EC2A0_player.posZ - ((func_8002FB70(ang) * 100) >> 12)),
                      0, 0x100);
    }
}
