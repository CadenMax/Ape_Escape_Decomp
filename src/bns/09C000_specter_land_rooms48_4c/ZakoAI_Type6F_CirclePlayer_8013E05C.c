#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern s32 Math_AngleXZ_80046360(s32, s32);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern void Zako_WalkToXZ_80055AC0(Zako *, s16, s16, s16);
extern void Zako_StepOrbitAngle_80055A08(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);

void ZakoAI_Type6F_CirclePlayer_8013E05C(Zako *z) {
    s32 dist;
    s32 ang;
    s32 rad;
    s32 scale;
    s32 base;

    dist = Math_AngleXZ_80046360(z->posX - D_800EC2A0_player.posX, z->posZ - D_800EC2A0_player.posZ);
    ang = func_8002FB70(z->orbitAngle) / 32;
    if (z->flags.h[1] & 1) {
        Zako_StepSpeedRamp_80056DE4(z, 0x28, 0x14, 0);
    }
    rad = (dist + 0x200) % 4096;
    scale = ang + 0x12C;
    Zako_WalkToXZ_80055AC0(z,
                  (u16)D_800EC2A0_player.posX + ((func_8002FC40(rad) * scale) >> 12),
                  (u16)D_800EC2A0_player.posZ + ((func_8002FB70(rad) * scale) >> 12),
                  (s16) z->unkA8 >> 3);
    Zako_StepOrbitAngle_80055A08(z, 0x10);
    base = z->posY + 0xB4;
    z->velY = (D_800EC2A0_player.posY - base - ang) >> 3;
    Obj_ApplyVelocity_80055510(z);
}
