#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern u16 D_800AE9D2_rand2;

extern void ZakoAI_Type3E_Init_80140760(void);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type3E_ChasePlayer_80140684(Zako *);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void ZakoAI_Type3E_Die_8014055C(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern void ZakoAI_Type3E_ReturnHome_801406D8(Zako *);
extern s32 Math_InSquareXZ_80056E9C(s32, s32, s32);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern void ZakoAI_Type3E_CheckHit_801405AC(Zako *);

// ZAKO type 0x3E (level 4): flier with a loop SE that circles home and swoops at Spike when he is above it.
void ZakoAI_Type3E_Update_801407F8(Zako *arg0) {
    s32 temp_v0;
    u16 temp;

    if (!((arg0->flags.w >> 3) & 1)) {
        ZakoAI_Type3E_Init_80140760();
        arg0->flags.w |= 8;
    }
    switch (arg0->state) {
    case 1:
        Zako_OrbitHome_80055E8C(arg0, 0x32);
        arg0->velY = 0;
        Obj_ApplyVelocity_80055510(arg0);
        if ((arg0->homeY < D_800EC2C8_playerPosY) && ((D_800EC2C8_playerPosY - arg0->homeY) < 0x800) &&
            (Zako_SeesPlayer_800567D8(arg0, 0x168, -0x1000, 0x400) != 0)) {
            arg0->state = 2;
            arg0->turnSpeed = 0x71;
            temp = (D_800AE9D2_rand2 * 5) + 1;
            D_800AE9D2_rand2 = temp;
            Obj_Countdown_800558AC(arg0, ((((u32) temp >> 8) * 5) >> 6) + 0x28);
        }
        break;
    case 2:
        ZakoAI_Type3E_ChasePlayer_80140684(arg0);
        if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
            ZakoAI_Type3E_Die_8014055C(arg0);
            return;
        }
        arg0->hit[0] = Zako_AddHitSphereNear_80058240(arg0, 0x32, (s16) arg0->posX, (s16) arg0->posY,
                                    (s16) arg0->posZ, arg0->attack, arg0->collFlags);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 3;
        }
        break;
    case 3:
        ZakoAI_Type3E_ReturnHome_801406D8(arg0);
        if (Math_InSquareXZ_80056E9C(arg0->homeX - arg0->posX, arg0->homeZ - arg0->posZ, arg0->areaRadius) != 0) {
            temp_v0 = arg0->homeY - arg0->posY;
            if (temp_v0 < 0) {
                goto neg;
            }
            if (temp_v0 < 0x14) {
                goto block21;
            }
            goto end;
        neg:
            if ((arg0->posY - arg0->homeY) >= 0x14) {
                goto end;
            }
        block21:
            arg0->orbitAngle = (Math_AngleXZ_80046360(arg0->posX - arg0->homeX, arg0->posZ - arg0->homeZ) + 0x1400) % 0x1000;
            arg0->state = 1;
            arg0->velY = 0;
            arg0->turnSpeed = 0x7D;
            arg0->posY = arg0->homeY;
        }
        break;
    }
end:
    ZakoAI_Type3E_CheckHit_801405AC(arg0);
}
