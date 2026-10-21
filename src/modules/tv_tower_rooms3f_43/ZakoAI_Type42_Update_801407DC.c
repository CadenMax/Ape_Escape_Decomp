#include "ctx.h"
#include "zako.h"
#include "player.h"
#include "game.h"

typedef struct Entry {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} Entry;


typedef struct {
    s16 x, y, z;
} Vec3s;

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern u16 D_800AE9D2_rand2;
extern u16 D_800AE9D0_rand1;

extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void ZakoAI_Type42_LoadParts_8013FD8C(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern s32 ZakoAI_Type42_TakeHit_80140298(Zako *);
extern void ZakoAI_Type42_HandleSignal_8014020C(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type42_DeathBursts_80140670(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Effect_Explosion_8006B450(s16, s16, s16);
extern void Effect_Spawn_80069918(s32, Vec3s *);
extern void Effect_SpawnZigzag_80070BD0(void *, s32, s32, s32);
extern void Sound_FreeLoopSlot_800881F8(s32);
extern s32 ZakoAI_Type42_Emerge_8013FEE8(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void ZakoAI_Type42_DrawGlow_801404A4(Zako *, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern void ZakoAI_Type42_FireShot_8013F630(Zako *, s32, s32, s32, s32);
extern s32 ZakoAI_Type42_ReloadTime_801404EC(Zako *);
extern void ZakoAI_Type42_AddBodyHitSphere_80140578(Zako *);
extern void ZakoAI_Type42_DrawPart_8013F550(s32);
extern void ZakoAI_Type42_DrawAnimPart_801400A4(Zako *);

void ZakoAI_Type42_Update_801407DC(Zako *a) {
    Vec3s v;

    if (((a->flags.w >> 3) & 1) == 0) {
        a->collFlags = -0x3EFF;
        a->life = 5;
        a->flags.bits.hittable = 0;
        a->flags.bits.b24 = 1;
        a->flags.bits.b15 = 0;
        a->flags.bits.b0 = 0;
        a->radius = 0xFA;
        a->flags.bits.b0 = 0;
        a->height = 0x1EA;
        a->attack = 0;
        a->size = 0;
        a->flags.bits.hasAttach = 1;
        a->attach0 = Zako_AllocAttachPoint_80057160(a, 7, 0xD9);
        Zako_DisableCollision_80051E54(a);
        a->unkDE = 0;

        if (a->pathLen != 0) {
            Zako_FacePathPoint_8005868C(a, 1);
        }

        a->anim = 2;
        a->posY = a->homeY;
        a->homeY -= 0x68;
        a->animFrame = ((Entry *)a->animTable)[2].start;
        ZakoAI_Type42_LoadParts_8013FD8C(a);
        a->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(a, a->radius);

    if (ZakoAI_Type42_TakeHit_80140298(a) == 0) {
        ZakoAI_Type42_HandleSignal_8014020C(a);
        a->monkeySignal = 0;

        switch (a->state) {
        case 5:
            if (a->animFrame >= ((Entry *)a->animTable)[a->anim].end) {
                a->state = 3;
                a->anim = 0;
                a->animFrame = ((Entry *)a->animTable)[0].start;
                Obj_Countdown_800558AC(a, 0);
            }
            break;
        case 6:
            a->status = 2;
            a->velY += 7;
            a->posY += a->velY;
            a->rotX += 5;
            a->rotZ += 5;
            ZakoAI_Type42_DeathBursts_80140670(a);
            Zako_ClampAnimFrame_800570F4(a, ((Entry *)a->animTable)[a->anim].end);

            if (a->homeY + 100 < a->posY) {
                a->posY = a->homeY + 100;
                a->state = 7;
                Obj_PlaySE_80055424(a, 0x4D);
                Effect_Explosion_8006B450(a->posX, a->posY, a->posZ);
            }
            break;
        case 7:
            a->status = 2;
            Zako_ClampAnimFrame_800570F4(a, ((Entry *)a->animTable)[a->anim].end);

            if (D_800EC410_game.frame % 20 < 5) {
                v.x = a->posX + ((((u16)(D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1)) >> 8) - 0x80) * 2;
                v.y = a->posY - (((u16)(D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1)) >> 8) - 0x12C;
                v.z = a->posZ + ((((u16)(D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1)) >> 8) - 0x80) * 2;
                Effect_Spawn_80069918(7, &v);
                Effect_SpawnZigzag_80070BD0(&a->posX, 1, 0, 0x100);

                if ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0xF) == 0) {
                    Obj_PlaySE_80055424(a, 0x5B);
                }
            }
            break;
        case 2:
            if (!(a->flags.w & 1)) {
                a->size = 0;
                a->posY = a->homeY + 0x68;
                Zako_DisableCollision_80051E54(a);
                a->unkDE = 0;
                ZakoAI_Type42_LoadParts_8013FD8C(a);

                if (a->loopSE != -1) {
                    Sound_FreeLoopSlot_800881F8(a->loopSE);
                }

                a->loopSE = -1;
            } else if (ZakoAI_Type42_Emerge_8013FEE8(a) != 0) {
                a->state = 3;
                a->anim = 0;
                a->animFrame = ((Entry *)a->animTable)[0].start;
                Obj_Countdown_800558AC(a, 0xF);
            }
            break;
        case 3:
            Obj_TurnToward_8005687C(a, D_800EC2A0_player.posX - a->posX, D_800EC2A0_player.posZ - a->posZ, 0, a->turnSpeed);
            ZakoAI_Type42_DrawGlow_801404A4(a, 0);

            if (Obj_Countdown_800558AC(a, -1) == 0) {
                if (Zako_SeesPlayer_800567D8(a, 0x5A, 0xB50, 0x1200) != 0) {
                    a->state = 4;
                    a->anim = 3;
                    a->animFrame = ((Entry *)a->animTable)[3].start;
                }
            }
            break;
        case 4:
            Obj_TurnToward_8005687C(a, D_800EC2A0_player.posX - a->posX, D_800EC2A0_player.posZ - a->posZ, 0, a->turnSpeed);

            if (a->animFrame == ((Entry *)a->animTable)[a->anim].start + 15) {
                ZakoAI_Type42_FireShot_8013F630(a, 0, 0xC8, 0x1C2, 0);
            }

            ZakoAI_Type42_DrawGlow_801404A4(a, 1);

            if (a->animFrame >= ((Entry *)a->animTable)[a->anim].end) {
                a->state = 3;
                a->anim = 0;
                a->animFrame = ((Entry *)a->animTable)[0].start;
                Obj_Countdown_800558AC(a, ZakoAI_Type42_ReloadTime_801404EC(a));
            }
            break;
        }

        ZakoAI_Type42_AddBodyHitSphere_80140578(a);
    }

    ZakoAI_Type42_DrawPart_8013F550(0);
    ZakoAI_Type42_DrawPart_8013F550(1);
    ZakoAI_Type42_DrawAnimPart_801400A4(a);
}
