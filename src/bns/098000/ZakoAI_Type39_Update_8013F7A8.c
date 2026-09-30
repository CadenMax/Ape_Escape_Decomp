#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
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
extern u8 D_800B1DB0[];

extern void ZakoAI_Type39_Init_8013F528(Zako *);
extern void func_80058154(Zako *, s16);
extern void ZakoAI_Type39_BodyHitSphere_8013F37C(Zako *);
extern void ZakoAI_Type39_Exhaust_8013F6FC(Zako *);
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
extern void Zako_LoadModel_80052058(Zako *, s32);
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

// ZAKO type 0x39, the second form of type 0x56: 14 life; charges at Spike until it hits the arena edge, then is open to hits; its death signals the end of the fight (cutscene 3).
void ZakoAI_Type39_Update_8013F7A8(Zako *arg0) {
    Vec3s v;
    s32 i;
    u16 t;

    if (((arg0->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type39_Init_8013F528(arg0);
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    ZakoAI_Type39_BodyHitSphere_8013F37C(arg0);
    switch (arg0->state) {
    case 1:
        ZakoAI_Type39_Exhaust_8013F6FC(arg0);
        if (((D_800EC2C8_playerPosY - arg0->posY) < 0 ? -(D_800EC2C8_playerPosY - arg0->posY) : (D_800EC2C8_playerPosY - arg0->posY)) < 30 &&
            Player_WithinXZ_80057114(arg0->posX, arg0->posZ, 0x600) == 0) {
            ZakoAI_Type39_StartTurn_8013F5F8(arg0);
        } else {
            ZakoAI_Type39_CheckHit_8013F64C(arg0);
        }
        break;
    case 2:
        ZakoAI_Type39_Exhaust_8013F6FC(arg0);
        ZakoAI_Type39_CheckHit_8013F64C(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            ZakoAI_Type39_StartTurn_8013F5F8(arg0);
        }
        break;
    case 3:
        Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - arg0->posX, D_800EC2A0_player.posZ - arg0->posZ, 0, 0x1000);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            if (arg0->life != 0) {
                arg0->state = 4;
                arg0->anim = 0;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                Obj_Countdown_800558AC(arg0, 0x1E);
                ZakoAI_Type39_Dust_8013F450(arg0);
            } else {
                arg0->state = 6;
                arg0->anim = 5;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            }
        }
        break;
    case 4:
        if (arg0->countdown != 0) {
            arg0->countdown--;
            Zako_TurnToPlayer_8005698C(arg0);
        }
        Zako_SetForwardVel_80056220(arg0, 0x2D);
        if (Zako_IsOutsideArea_80055390(arg0, 0) != 0) {
            arg0->state = 5;
            arg0->anim = 2;
            arg0->animFrame = ((Entry *)arg0->animTable)[2].unk0;
            arg0->velX /= -2;
            arg0->velZ /= -2;
            arg0->turnLeft = 0;
            Zako_ShakeCamera_800553EC(arg0, 1);
            Zako_LoadModel_80052058(arg0, 0x39);
            Obj_PlaySE_80055424(arg0, 0xB2);
            ZakoAI_Type39_StopLoopSE_8013F490(arg0);
            D_80140D50_regroupFlag = 1;
            Sound_PlaySE_800878D0(0x79);
            for (i = 0; i < 32; i++) {
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.x = arg0->posX + (((D_800AE9D0_rand1 >> 8) - 0x80) * 2);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.y = arg0->posY - (D_800AE9D0_rand1 >> 8);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.z = arg0->posZ + (((D_800AE9D0_rand1 >> 8) - 0x80) * 2);
                Effect_Spawn_80069918(6, &v);
            }
            v.x = arg0->posX + arg0->dir.vx / 16;
            v.y = arg0->posY - 0x100;
            v.z = arg0->posZ + arg0->dir.vz / 16;
            Effect_SpawnRings_800702E4(&v, D_800B1DB0, 1, 0, &arg0->dir.vx);
        } else {
            if (arg0->anim == 1) {
                ZakoAI_Type39_Dust_8013F450(arg0);
            }
            Obj_ApplyVelocity_80055510(arg0);
        }
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2 && arg0->anim == 0) {
            arg0->anim = 1;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            ZakoAI_Type39_SetLoopSE_8013F4D4(arg0, 0x7C);
        }
        break;
    case 5:
        Obj_ApplyVelocity_80055510(arg0);
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 2;
            arg0->anim = 3;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            Obj_Countdown_800558AC(arg0, 0x3C);
            D_80140D40_hittable = 1;
            ZakoAI_Type39_SetLoopSE_8013F4D4(arg0, 0xB1);
        }
        break;
    case 6:
        if (arg0->animFrame == ((Entry *)arg0->animTable)[arg0->anim].unk2 - 10) {
            Zako_ShakeCamera_800553EC(arg0, 2);
            for (i = 0; i < 24; i++) {
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.x = arg0->posX + (((D_800AE9D0_rand1 >> 8) - 0x80) * 4);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.y = arg0->posY - (D_800AE9D0_rand1 >> 9);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.z = arg0->posZ + (((D_800AE9D0_rand1 >> 8) - 0x80) * 4);
                Effect_Spawn_80069918(0x16, &v);
                Effect_Spawn_80069918(6, &v);
            }
            v.x = arg0->posX;
            v.y = arg0->posY - 0x20;
            v.z = arg0->posZ;
            Effect_SpawnRings_800702E4(&v, D_800B1DB0, 1, 0, 0);
            Sound_PlaySE_800878D0(0x79);
        }
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            ZakoAI_Type39_SignalFightEnd_8013E7A0();
            Zako_Kill_80051EB8(arg0, 0);
        }
        break;
    }
}
