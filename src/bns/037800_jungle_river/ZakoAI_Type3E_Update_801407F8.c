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
void ZakoAI_Type3E_Update_801407F8(Zako *z) {
    s32 dy;
    u16 r;

    if (!((z->flags.w >> 3) & 1)) {
        ZakoAI_Type3E_Init_80140760();
        z->flags.w |= 8;
    }
    switch (z->state) {
    case 1:
        Zako_OrbitHome_80055E8C(z, 0x32);
        z->velY = 0;
        Obj_ApplyVelocity_80055510(z);
        if ((z->homeY < D_800EC2C8_playerPosY) && ((D_800EC2C8_playerPosY - z->homeY) < 0x800) &&
            (Zako_SeesPlayer_800567D8(z, 0x168, -0x1000, 0x400) != 0)) {
            z->state = 2;
            z->turnSpeed = 0x71;
            r = (D_800AE9D2_rand2 * 5) + 1;
            D_800AE9D2_rand2 = r;
            Obj_Countdown_800558AC(z, ((((u32) r >> 8) * 5) >> 6) + 0x28);
        }
        break;
    case 2:
        ZakoAI_Type3E_ChasePlayer_80140684(z);
        if (Zako_PopHitResult_8005830C(z, 0) == 6) {
            ZakoAI_Type3E_Die_8014055C(z);
            return;
        }
        z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0x32, (s16) z->posX, (s16) z->posY,
                                    (s16) z->posZ, z->attack, z->collFlags);
        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 3;
        }
        break;
    case 3:
        ZakoAI_Type3E_ReturnHome_801406D8(z);
        if (Math_InSquareXZ_80056E9C(z->homeX - z->posX, z->homeZ - z->posZ, z->areaRadius) != 0) {
            dy = z->homeY - z->posY;
            if (dy < 0) {
                goto neg;
            }
            if (dy < 0x14) {
                goto block21;
            }
            goto end;
        neg:
            if ((z->posY - z->homeY) >= 0x14) {
                goto end;
            }
        block21:
            z->orbitAngle = (Math_AngleXZ_80046360(z->posX - z->homeX, z->posZ - z->homeZ) + 0x1400) % 0x1000;
            z->state = 1;
            z->velY = 0;
            z->turnSpeed = 0x7D;
            z->posY = z->homeY;
        }
        break;
    }
end:
    ZakoAI_Type3E_CheckHit_801405AC(z);
}
