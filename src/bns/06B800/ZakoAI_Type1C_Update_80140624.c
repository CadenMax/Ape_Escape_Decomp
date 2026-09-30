#include "ctx.h"
#include "zako.h"

extern u8 D_800E7860_zakoGen[];

extern void ZakoAI_Type1C_Respawn_80140590(Zako *);
extern void func_80058154(Zako *, s16);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern u8 Sound_AddLoopEntry_8008850C(s32, s32, void *);
extern void Zako_FollowPath_800585F0(Zako *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void ZakoAI_Type1C_CheckHit_8014045C(Zako *);
extern void ZakoAI_Type1C_Shatter_801404FC(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_EnableCollision_80051DEC(Zako *);

void ZakoAI_Type1C_Update_80140624(Zako *arg0) {
    if (((arg0->flags.w >> 3) & 1) == 0) {
        arg0->turnSpeed = 0x5B;
        arg0->shadowSize = 0x190;
        arg0->radius = 0x118;
        arg0->viewRadius = 0x2BC;
        arg0->attack = 1;
        arg0->collFlags = -0x7EFD;
        arg0->size = 0xA;
        arg0->flags.w &= ~0x1000;
        arg0->velZ = 0;
        arg0->velY = 0;
        arg0->velX = 0;
        arg0->orbitAngle = 0;
        arg0->pathIdx = 0;
        arg0->flags.w = (arg0->flags.w & ~0x40) | 0x40000;
        ZakoAI_Type1C_Respawn_80140590(arg0);
        arg0->anim = 0;
        arg0->animFrame = arg0->animTable[0];
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    switch (arg0->state) {
    case 1:
        arg0->animFrame = arg0->animTable[arg0->anim * 2];
        arg0->velY += 0xE;
        arg0->posY += arg0->velY;
        if (arg0->homeY < arg0->posY) {
            arg0->unk8F++;
            arg0->posY = arg0->homeY;
            Obj_PlaySE_80055424(arg0, 0x4D);
            if (arg0->unk8F >= 4) {
                arg0->state = 2;
                arg0->loopSE = Sound_AddLoopEntry_8008850C(0x707C, 0x1000, &arg0->posX);
                return;
            }
            arg0->velY = arg0->velY / -3;
        }
        break;
    case 2:
        Zako_FollowPath_800585F0(arg0, 0x28, 1, 1);
        Obj_ApplyVelocity_80055510(arg0);
        ZakoAI_Type1C_CheckHit_8014045C(arg0);
        break;
    case 3:
        D_800E7860_zakoGen[1]--;
        ZakoAI_Type1C_Shatter_801404FC(arg0);
        arg0->state = 4;
        Obj_Countdown_800558AC(arg0, 0xF0);
        Zako_DisableCollision_80051E54(arg0);
        arg0->size = 0;
        break;
    case 4:
        arg0->status = 1;
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            Zako_EnableCollision_80051DEC(arg0);
            arg0->size = 0xA;
            ZakoAI_Type1C_Respawn_80140590(arg0);
        }
        break;
    }
}
