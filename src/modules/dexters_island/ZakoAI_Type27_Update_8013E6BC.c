#include "ctx.h"
#include "player.h"
#include "zako.h"
#define ABS(x) ((x) < 0 ? -(x) : (x))

extern Player D_800EC2A0_player;
extern s32 D_800EC2C8_playerPosY;
extern u16 D_800AE9D2_rand2;

extern u8 Sound_AddLoopEntry_8008850C(s32, s32, void *);
extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_ChasePlayer_80055C20(Zako *, s32);
extern s32 rsin(s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void ZakoAI_Type27_Die_8013E620(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s16, s32, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Zako_SetForwardVel_80056220(Zako *, s32);
extern s32 Math_InSquareXZ_80056E9C(s32, s32, s32);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern void ZakoAI_Type27_CheckSpikeHit_8013E670(Zako *);

void ZakoAI_Type27_Update_8013E6BC(Zako *a) {

    if (((a->flags.w >> 3) & 1) == 0) {
        a->shadowSize = 0x32;
        a->turnSpeed = 0x7D;
        a->attack = 1;
        a->collFlags = -0x7EFD;
        a->size = 4;
        a->height = 0x64;
        a->orbitAngle = 0;
        a->drops = 0;
        a->flags.w &= ~0x1000;
        a->loopSE = Sound_AddLoopEntry_8008850C(0x70BA, 0x600, &a->posX);
        Zako_InitOrbit_80055F3C(a, 0x32);
        a->anim = 0;
        a->animFrame = a->animTable[0];
        a->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(a, a->radius);

    switch (a->state) {
    case 1:
        Zako_OrbitHome_80055E8C(a, 0x32);
        a->velY = 0;
        Obj_ApplyVelocity_80055510(a);

        if (a->homeY < D_800EC2A0_player.posY && D_800EC2A0_player.posY - a->homeY < 0x800) {
            if (Zako_GetGroundY_80056C78(a, 0, 0, 0) >= D_800EC2A0_player.posY) {
                if (Zako_SeesPlayer_800567D8(a, 0x168, -0x1000, 0x400) != 0) {
                    a->state = 2;
                    a->turnSpeed = 0x71;
                    D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
                    Obj_Countdown_800558AC(a, ((u32)(((D_800AE9D2_rand2 & 0xFFFF) >> 8) * 5) >> 6) + 0x28);
                }
            }
        }
        break;
    case 2: {
        s32 d;
        Zako_ChasePlayer_80055C20(a, 0x12);
        a->orbitAngle = (a->orbitAngle + 0xAA) % 0x1000;
        {
            s32 t = a->posY + 0x100;
            d = (D_800EC2C8_playerPosY - t) >> 3;
        }

        if (ABS(d) > 0x32) {
            d = (d > 0) ? 0x32 : -0x32;
        }

        a->velY = d + ((rsin(a->orbitAngle) * 30) >> 12);
        Obj_ApplyVelocity_80055510(a);

        if (Zako_PopHitResult_8005830C(a, 0) == 6) {
            ZakoAI_Type27_Die_8013E620(a);
            return;
        }

        a->hit[0] = Zako_AddHitSphereNear_80058240(a, 0x32, a->posX, a->posY, a->posZ, a->attack, a->collFlags);

        if (Zako_GetGroundY_80056C78(a, 0, 0, 0) < a->posY) {
            a->state = 3;
        }

        if (Obj_Countdown_800558AC(a, -1) == 0) {
            a->state = 3;
        }
        break;
    }
    case 3: {
        s32 d;
        Obj_TurnToward_8005687C(a, a->homeX - a->posX, a->homeZ - a->posZ, 0, a->turnSpeed);
        Zako_SetForwardVel_80056220(a, 0x12);
        a->orbitAngle = (a->orbitAngle + 0xAA) % 0x1000;
        d = (a->homeY - a->posY) >> 2;
        if (ABS(d) > 0x14) {
            d = (d > 0) ? 0x14 : -0x14;
        }

        a->velY = d + ((rsin(a->orbitAngle) * 30) >> 12);
        Obj_ApplyVelocity_80055510(a);

        if (Math_InSquareXZ_80056E9C(a->homeX - a->posX, a->homeZ - a->posZ, a->areaRadius) != 0) {
            if (ABS(a->homeY - a->posY) < 0x14) {
                a->orbitAngle = (Math_AngleXZ_80046360(a->posX - a->homeX, a->posZ - a->homeZ) + 0x1400) % 0x1000;
                a->state = 1;
                a->velY = 0;
                a->turnSpeed = 0x7D;
                a->posY = a->homeY;
            }
        }
        break;
    }
    }

    ZakoAI_Type27_CheckSpikeHit_8013E670(a);
}
