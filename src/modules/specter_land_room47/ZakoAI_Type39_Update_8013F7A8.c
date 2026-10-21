#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Entry;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern s32 D_800EC2C8_playerPosY;
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;
extern s32 D_80140D50_regroupFlag;
extern s32 D_80140D40_hittable;
extern u8 D_800B1DB0_ringTemplate3[];

extern void ZakoAI_Type39_Init_8013F528(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void ZakoAI_Type39_BodyHitSphere_8013F37C(Zako *);
extern void ZakoAI_Type39_DownedSparkles_8013F6FC(Zako *);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void ZakoAI_Type39_CheckHit_8013F64C(Zako *);
extern void ZakoAI_Type39_StartTurn_8013F5F8(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void ZakoAI_Type39_Dust_8013F450(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Zako_SetForwardVel_80056220(Zako *, s32);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern void Zako_ShakeCamera_800553EC(Zako *, s32);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type39_StopLoopSE_8013F490(Zako *);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Spawn_80069918(s32, Vec3s *);
extern void Effect_SpawnRings_800702E4(Vec3s *, void *, s32, s32, void *);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void ZakoAI_Type39_SetLoopSE_8013F4D4(Zako *, s32);
extern void ZakoAI_Type39_SignalFightEnd_8013E7A0();
extern void Zako_Kill_80051EB8(Zako *, s32);

#define RAND8() (t = D_800AE9D0_rand1 * 5 + 1, D_800AE9D0_rand1 = t, t >> 8)
#define RAND9() (t = D_800AE9D0_rand1 * 5 + 1, D_800AE9D0_rand1 = t, t >> 9)

// ZAKO type 0x39, the second form of type 0x56: 14 life; it starts on its back, open to hits; after a hit, or when Spike is level with it and more than 0x600 away, it turns and charges at him until it leaves its area, bounces back and lies open to hits again for 0x3C frames; its death signals the end of the fight (cutscene 3).
void ZakoAI_Type39_Update_8013F7A8(Zako *z) {
    Vec3s v;
    s32 i;
    u16 t;

    if (((z->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type39_Init_8013F528(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    ZakoAI_Type39_BodyHitSphere_8013F37C(z);

    switch (z->state) {
    case 1:
        ZakoAI_Type39_DownedSparkles_8013F6FC(z);

        if (((D_800EC2C8_playerPosY - z->posY) < 0 ? -(D_800EC2C8_playerPosY - z->posY) : (D_800EC2C8_playerPosY - z->posY)) < 30 &&
            Player_WithinXZ_80057114(z->posX, z->posZ, 0x600) == 0) {
            ZakoAI_Type39_StartTurn_8013F5F8(z);
        } else {
            ZakoAI_Type39_CheckHit_8013F64C(z);
        }
        break;
    case 2:
        ZakoAI_Type39_DownedSparkles_8013F6FC(z);
        ZakoAI_Type39_CheckHit_8013F64C(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            ZakoAI_Type39_StartTurn_8013F5F8(z);
        }
        break;
    case 3:
        Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ, 0, 0x1000);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            if (z->life != 0) {
                z->state = 4;
                z->anim = 0;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                Obj_Countdown_800558AC(z, 0x1E);
                ZakoAI_Type39_Dust_8013F450(z);
            } else {
                z->state = 6;
                z->anim = 5;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            }
        }
        break;
    case 4:
        if (z->countdown != 0) {
            z->countdown--;
            Zako_TurnToPlayer_8005698C(z);
        }

        Zako_SetForwardVel_80056220(z, 0x2D);

        if (Zako_IsOutsideArea_80055390(z, 0) != 0) {
            z->state = 5;
            z->anim = 2;
            z->animFrame = ((Entry *)z->animTable)[2].start;
            z->velX /= -2;
            z->velZ /= -2;
            z->turnLeft = 0;
            Zako_ShakeCamera_800553EC(z, 1);
            Zako_SetTypeModel_80052058(z, 0x39);
            Obj_PlaySE_80055424(z, 0xB2);
            ZakoAI_Type39_StopLoopSE_8013F490(z);
            D_80140D50_regroupFlag = 1;
            Sound_PlaySE_800878D0(0x79);

            for (i = 0; i < 32; i++) {
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.x = z->posX + (((D_800AE9D0_rand1 >> 8) - 0x80) * 2);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.y = z->posY - (D_800AE9D0_rand1 >> 8);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.z = z->posZ + (((D_800AE9D0_rand1 >> 8) - 0x80) * 2);
                Effect_Spawn_80069918(6, &v);
            }

            v.x = z->posX + z->dir.vx / 16;
            v.y = z->posY - 0x100;
            v.z = z->posZ + z->dir.vz / 16;
            Effect_SpawnRings_800702E4(&v, D_800B1DB0_ringTemplate3, 1, 0, &z->dir.vx);
        } else {
            if (z->anim == 1) {
                ZakoAI_Type39_Dust_8013F450(z);
            }

            Obj_ApplyVelocity_80055510(z);
        }

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end && z->anim == 0) {
            z->anim = 1;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            ZakoAI_Type39_SetLoopSE_8013F4D4(z, 0x7C);
        }
        break;
    case 5:
        Obj_ApplyVelocity_80055510(z);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 2;
            z->anim = 3;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            Obj_Countdown_800558AC(z, 0x3C);
            D_80140D40_hittable = 1;
            ZakoAI_Type39_SetLoopSE_8013F4D4(z, 0xB1);
        }
        break;
    case 6:
        if (z->animFrame == ((Entry *)z->animTable)[z->anim].end - 10) {
            Zako_ShakeCamera_800553EC(z, 2);

            for (i = 0; i < 24; i++) {
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.x = z->posX + (((D_800AE9D0_rand1 >> 8) - 0x80) * 4);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.y = z->posY - (D_800AE9D0_rand1 >> 9);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.z = z->posZ + (((D_800AE9D0_rand1 >> 8) - 0x80) * 4);
                Effect_Spawn_80069918(0x16, &v);
                Effect_Spawn_80069918(6, &v);
            }

            v.x = z->posX;
            v.y = z->posY - 0x20;
            v.z = z->posZ;
            Effect_SpawnRings_800702E4(&v, D_800B1DB0_ringTemplate3, 1, 0, 0);
            Sound_PlaySE_800878D0(0x79);
        }

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            ZakoAI_Type39_SignalFightEnd_8013E7A0();
            Zako_Kill_80051EB8(z, 0);
        }
        break;
    }
}
