#include "ctx.h"
#include "player.h"
#include "zako.h"
#include "game.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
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
extern void func_80058154(Zako *, s16);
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

// ZAKO type 0x42/0x4C (level 21): hides in the floor until a monkey signal (unkCF == 1) raises it; turns to Spike and lobs shells; only hits whose shape has unk24 & 0xFF00 == 0x800 hurt it (5 life), others play SE 0x67.
void ZakoAI_Type42_Update_8013EEB4(Zako *arg0) {
    Vec3s sp18;

    if (((arg0->flags.w >> 3) & 1) == 0) {
        arg0->collFlags = -0x3EFF;
        arg0->life = 5;
        arg0->attack = 0;
        arg0->flags.w &= ~0x1000;
        arg0->flags.w &= ~0x3000000;
        arg0->flags.w |= 0x1000000;
        arg0->flags.w &= ~0x8000;
        arg0->flags.w &= ~1;
        arg0->radius = 0xFA;
        arg0->flags.w &= ~1;
        arg0->viewRadius = 0x1EA;
        arg0->size = 0;
        arg0->flags.w |= 0x2000;
        arg0->attach0 = Zako_AllocAttachPoint_80057160(arg0, 7, 0xD9);
        Zako_DisableCollision_80051E54(arg0);
        arg0->unkDE = 0;
        if (arg0->pathLen != 0) {
            Zako_FacePathPoint_8005868C(arg0, 1);
        }
        arg0->anim = 2;
        arg0->posY = arg0->homeY;
        arg0->homeY -= 0x68;
        arg0->animFrame = ((Entry *)arg0->animTable)[2].unk0;
        ZakoAI_Type42_LoadParts_8013E464(arg0);
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    if (ZakoAI_Type42_TakeHit_8013E970(arg0) == 0) {
        ZakoAI_Type42_HandleSignal_8013E8E4(arg0);
        arg0->monkeySignal = 0;
        switch (arg0->state) {
        case 5:
            if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
                arg0->state = 3;
                arg0->anim = 0;
                arg0->animFrame = ((Entry *)arg0->animTable)[0].unk0;
                Obj_Countdown_800558AC(arg0, 0);
            }
            break;
        case 6:
            arg0->status = 2;
            arg0->velY += 7;
            arg0->posY += arg0->velY;
            arg0->rotX += 5;
            arg0->rotZ += 5;
            ZakoAI_Type42_DeathBursts_8013ED48(arg0);
            Zako_ClampAnimFrame_800570F4(arg0, ((Entry *)arg0->animTable)[arg0->anim].unk2);
            if (arg0->homeY + 100 < arg0->posY) {
                arg0->posY = arg0->homeY + 100;
                arg0->state = 7;
                Obj_PlaySE_80055424(arg0, 0x4D);
                Effect_Explosion_8006B450(arg0->posX, arg0->posY, arg0->posZ);
            }
            break;
        case 7:
            arg0->status = 2;
            Zako_ClampAnimFrame_800570F4(arg0, ((Entry *)arg0->animTable)[arg0->anim].unk2);
            if (D_800EC410_game.frame % 20 < 5) {
                D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
                sp18.x = arg0->posX + (((D_800AE9D2_rand2 >> 8) - 0x80) * 2);
                D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
                sp18.y = arg0->posY - (D_800AE9D2_rand2 >> 8) - 0x12C;
                D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
                sp18.z = arg0->posZ + (((D_800AE9D2_rand2 >> 8) - 0x80) * 2);
                Effect_Spawn_80069918(7, &sp18);
                Effect_SpawnZigzag_80070BD0(&arg0->posX, 1, 0, 0x100);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                if (((D_800AE9D0_rand1 >> 8) & 0xF) == 0) {
                    Obj_PlaySE_80055424(arg0, 0x5B);
                }
            }
            break;
        case 2:
            if (!(arg0->flags.w & 1)) {
                arg0->size = 0;
                arg0->posY = arg0->homeY + 0x68;
                Zako_DisableCollision_80051E54(arg0);
                arg0->unkDE = 0;
                ZakoAI_Type42_LoadParts_8013E464(arg0);
                if (arg0->loopSE != -1) {
                    Sound_FreeLoopSlot_800881F8(arg0->loopSE);
                }
                arg0->loopSE = -1;
            } else if (ZakoAI_Type42_Emerge_8013E5C0(arg0) != 0) {
                arg0->state = 3;
                arg0->anim = 0;
                arg0->animFrame = ((Entry *)arg0->animTable)[0].unk0;
                Obj_Countdown_800558AC(arg0, 0xF);
            }
            break;
        case 3:
            Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - arg0->posX, D_800EC2A0_player.posZ - arg0->posZ, 0, arg0->turnSpeed);
            ZakoAI_Type42_DrawGlow_8013EB7C(arg0, 0);
            if (Obj_Countdown_800558AC(arg0, -1) == 0 && Zako_SeesPlayer_800567D8(arg0, 0x5A, 0xB50, 0x1200) != 0) {
                arg0->state = 4;
                arg0->anim = 3;
                arg0->animFrame = ((Entry *)arg0->animTable)[3].unk0;
            }
            break;
        case 4:
            Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - arg0->posX, D_800EC2A0_player.posZ - arg0->posZ, 0, arg0->turnSpeed);
            if (arg0->animFrame == ((Entry *)arg0->animTable)[arg0->anim].unk0 + 0xF) {
                ZakoAI_Type42_FireShot_8013D4FC(arg0, 0, 0xC8, 0x1C2, 0);
            }
            ZakoAI_Type42_DrawGlow_8013EB7C(arg0, 1);
            if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
                arg0->state = 3;
                arg0->anim = 0;
                arg0->animFrame = ((Entry *)arg0->animTable)[0].unk0;
                Obj_Countdown_800558AC(arg0, ZakoAI_Type42_ReloadTime_8013EBC4(arg0));
            }
            break;
        }
        ZakoAI_Type42_AddBodyHitSphere_8013EC50(arg0);
    }
    ZakoAI_Type42_DrawPart_8013D41C(0);
    ZakoAI_Type42_DrawPart_8013D41C(1);
    ZakoAI_Type42_DrawAnimPart_8013E77C(arg0);
}
