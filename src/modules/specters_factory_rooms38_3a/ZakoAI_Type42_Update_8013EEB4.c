#include "ctx.h"
#include "player.h"
#include "zako.h"
#include "game.h"

typedef struct Entry {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} Entry;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;

extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void ZakoAI_Type42_LoadParts_8013E464(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern s32 ZakoAI_Type42_TakeHit_8013E970(Zako *);
extern void ZakoAI_Type42_HandleSignal_8013E8E4(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type42_DeathBursts_8013ED48(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Effect_Explosion_8006B450(s16, s16, s16);
extern void Effect_Spawn_80069918(s32, Vec3s *);
extern void Effect_SpawnZigzag_80070BD0(void *, s32, s32, s32);
extern void Sound_FreeLoopSlot_800881F8(s32);
extern s32 ZakoAI_Type42_Emerge_8013E5C0(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void ZakoAI_Type42_DrawGlow_8013EB7C(Zako *, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern void ZakoAI_Type42_FireShot_8013D4FC(Zako *, s32, s32, s32, s32);
extern s32 ZakoAI_Type42_ReloadTime_8013EBC4(Zako *);
extern void ZakoAI_Type42_AddBodyHitSphere_8013EC50(Zako *);
extern void ZakoAI_Type42_DrawPart_8013D41C(s32);
extern void ZakoAI_Type42_DrawAnimPart_8013E77C(Zako *);

// ZAKO type 0x42/0x4C (level 21): hides in the floor until a monkey signal (monkeySignal == 1) raises it (the next signal lowers it again); turns to Spike and lobs shells. Hits count only outside states 2/5 and while Spike is within 0x1200 (XZ): those whose shape has unk24 & 0xFF00 == 0x800 cost one of 5 life, others play SE 0x67.
void ZakoAI_Type42_Update_8013EEB4(Zako *z) {
    Vec3s pos;

    if (((z->flags.w >> 3) & 1) == 0) {
        z->collFlags = -0x3EFF;
        z->life = 5;
        z->attack = 0;
        z->flags.w &= ~0x1000;
        z->flags.w &= ~0x3000000;
        z->flags.w |= 0x1000000;
        z->flags.w &= ~0x8000;
        z->flags.w &= ~1;
        z->radius = 0xFA;
        z->flags.w &= ~1;
        z->height = 0x1EA;
        z->size = 0;
        z->flags.w |= 0x2000;
        z->attach0 = Zako_AllocAttachPoint_80057160(z, 7, 0xD9);
        Zako_DisableCollision_80051E54(z);
        z->unkDE = 0;

        if (z->pathLen != 0) {
            Zako_FacePathPoint_8005868C(z, 1);
        }

        z->anim = 2;
        z->posY = z->homeY;
        z->homeY -= 0x68;
        z->animFrame = ((Entry *)z->animTable)[2].start;
        ZakoAI_Type42_LoadParts_8013E464(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (ZakoAI_Type42_TakeHit_8013E970(z) == 0) {
        ZakoAI_Type42_HandleSignal_8013E8E4(z);
        z->monkeySignal = 0;

        switch (z->state) {
        case 5:
            if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
                z->state = 3;
                z->anim = 0;
                z->animFrame = ((Entry *)z->animTable)[0].start;
                Obj_Countdown_800558AC(z, 0);
            }
            break;
        case 6:
            z->status = 2;
            z->velY += 7;
            z->posY += z->velY;
            z->rotX += 5;
            z->rotZ += 5;
            ZakoAI_Type42_DeathBursts_8013ED48(z);
            Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].end);

            if (z->homeY + 100 < z->posY) {
                z->posY = z->homeY + 100;
                z->state = 7;
                Obj_PlaySE_80055424(z, 0x4D);
                Effect_Explosion_8006B450(z->posX, z->posY, z->posZ);
            }
            break;
        case 7:
            z->status = 2;
            Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].end);

            if (D_800EC410_game.frame % 20 < 5) {
                D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
                pos.x = z->posX + (((D_800AE9D2_rand2 >> 8) - 0x80) * 2);
                D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
                pos.y = z->posY - (D_800AE9D2_rand2 >> 8) - 0x12C;
                D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
                pos.z = z->posZ + (((D_800AE9D2_rand2 >> 8) - 0x80) * 2);
                Effect_Spawn_80069918(7, &pos);
                Effect_SpawnZigzag_80070BD0(&z->posX, 1, 0, 0x100);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                if (((D_800AE9D0_rand1 >> 8) & 0xF) == 0) {
                    Obj_PlaySE_80055424(z, 0x5B);
                }
            }
            break;
        case 2:
            if (!(z->flags.w & 1)) {
                z->size = 0;
                z->posY = z->homeY + 0x68;
                Zako_DisableCollision_80051E54(z);
                z->unkDE = 0;
                ZakoAI_Type42_LoadParts_8013E464(z);

                if (z->loopSE != -1) {
                    Sound_FreeLoopSlot_800881F8(z->loopSE);
                }

                z->loopSE = -1;
            } else if (ZakoAI_Type42_Emerge_8013E5C0(z) != 0) {
                z->state = 3;
                z->anim = 0;
                z->animFrame = ((Entry *)z->animTable)[0].start;
                Obj_Countdown_800558AC(z, 0xF);
            }
            break;
        case 3:
            Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ, 0, z->turnSpeed);
            ZakoAI_Type42_DrawGlow_8013EB7C(z, 0);

            if (Obj_Countdown_800558AC(z, -1) == 0 && Zako_SeesPlayer_800567D8(z, 0x5A, 0xB50, 0x1200) != 0) {
                z->state = 4;
                z->anim = 3;
                z->animFrame = ((Entry *)z->animTable)[3].start;
            }
            break;
        case 4:
            Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ, 0, z->turnSpeed);

            if (z->animFrame == ((Entry *)z->animTable)[z->anim].start + 0xF) {
                ZakoAI_Type42_FireShot_8013D4FC(z, 0, 0xC8, 0x1C2, 0);
            }

            ZakoAI_Type42_DrawGlow_8013EB7C(z, 1);

            if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
                z->state = 3;
                z->anim = 0;
                z->animFrame = ((Entry *)z->animTable)[0].start;
                Obj_Countdown_800558AC(z, ZakoAI_Type42_ReloadTime_8013EBC4(z));
            }
            break;
        }

        ZakoAI_Type42_AddBodyHitSphere_8013EC50(z);
    }

    ZakoAI_Type42_DrawPart_8013D41C(0);
    ZakoAI_Type42_DrawPart_8013D41C(1);
    ZakoAI_Type42_DrawAnimPart_8013E77C(z);
}
