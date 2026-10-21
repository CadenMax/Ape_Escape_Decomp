#include "ctx.h"
#include "zako.h"
#include "game.h"
#define ABS(x) ((x) < 0 ? -(x) : (x))

typedef struct Entry {
    u16 start;                          // animTable entry: first frame
    u16 end;                            // animTable entry: last frame
} Entry;

extern Game D_800EC410_game;
extern u8 D_800E78A2_zakoGenTrigger;
extern s32 D_800EC2C8_playerPosY;
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;

extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_ChasePlayer_80055C20(Zako *, s32);
extern s32 rsin(s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s16, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Math_InSquareXZ_80056E9C(s32, s32, s32);
extern void Zako_WalkToXZ_80055AC0(Zako *, s32, s32, s32);

// ZAKO type 0x47 (level 27): waits at home y + 0x32 (0x32 below home, y grows down); when Spike is below home (by less than 0x800) and it sees him it chases him with a sine bob for 40-59 frames, or until its hit sphere touches a body (SE 0x70/0x71), then returns home. The room 0x33 test is shared with Trick Castle's copy (identical C body).
void ZakoAI_Type47_Update_8013D810(Zako *a) {
    s32 d;

    if (((a->flags.w >> 3) & 1) == 0) {
        a->shadowSize = 0x32;
        a->turnSpeed = 0x71;
        a->collFlags = -0x7EFF;
        a->orbitAngle = 0;
        a->attack = 0;
        a->size = 6;
        a->drops = 0;
        a->posY = a->homeY + 0x32;
        Zako_InitOrbit_80055F3C(a, 0x12);
        a->anim = 1;
        a->animFrame = ((Entry *)a->animTable)[1].start;
        a->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(a, a->radius);

    switch (a->state) {
    case 1:
        if (D_800EC410_game.room != 0x33 || D_800E78A2_zakoGenTrigger == 1) {
            if (a->homeY < D_800EC2C8_playerPosY && D_800EC2C8_playerPosY - a->homeY < 0x800) {
                if (Zako_SeesPlayer_800567D8(a, 0x168, -0x1000, 0x400) != 0) {
                    a->state = 2;
                    a->anim = 0;
                    a->animFrame = ((Entry *)a->animTable)[0].start;
                    D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
                    Obj_Countdown_800558AC(a, ((u32)(((D_800AE9D2_rand2 & 0xFFFF) >> 8) * 5) >> 6) + 0x28);
                }
            }
        }
        break;
    case 2:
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

        if (Zako_PopHitResult_8005830C(a, 0) != 6) {
            a->hit[0] = Zako_AddHitSphereNear_80058240(a, 0x32, a->posX, a->posY, a->posZ, a->attack, a->collFlags);

            if (a->animFrame == ((Entry *)a->animTable)[a->anim].start) {
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                if ((D_800AE9D0_rand1 >> 8) & 1) {
                    Obj_PlaySE_80055424(a, 0x70);
                } else {
                    Obj_PlaySE_80055424(a, 0x71);
                }
            }

            if (Obj_Countdown_800558AC(a, -1) != 0) {
                break;
            }
        }

        a->state = 3;
        break;
    case 3:
        d = (a->homeY - a->posY) >> 2;
        if (Math_InSquareXZ_80056E9C(a->homeX - a->posX, a->homeZ - a->posZ, 0x32) != 0 && ABS(d) < 0x14) {
            a->state = 1;
            a->anim = 1;
            a->velY = 0;
            a->posY = a->homeY + 0x32;
            a->animFrame = ((Entry *)a->animTable)[1].start;
            break;
        }

        Zako_WalkToXZ_80055AC0(a, a->homeX, a->homeZ, 0x12);
        a->orbitAngle = (a->orbitAngle + 0xAA) % 0x1000;

        if (ABS(d) > 0x14) {
            d = (d > 0) ? 0x14 : -0x14;
        }

        a->velY = d + ((rsin(a->orbitAngle) * 30) >> 12);
        Obj_ApplyVelocity_80055510(a);
        break;
    }
}
