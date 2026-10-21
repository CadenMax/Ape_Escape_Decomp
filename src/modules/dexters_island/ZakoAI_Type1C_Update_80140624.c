#include "ctx.h"
#include "zako.h"

extern ZakoGen D_800E7860_zakoGen;

extern void ZakoAI_Type1C_Respawn_80140590(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern u8 Sound_AddLoopEntry_8008850C(s32, s32, void *);
extern void Zako_FollowPath_800585F0(Zako *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void ZakoAI_Type1C_CheckHit_8014045C(Zako *);
extern void ZakoAI_Type1C_Shatter_801404FC(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_EnableCollision_80051DEC(Zako *);

void ZakoAI_Type1C_Update_80140624(Zako *z) {
    if (((z->flags.w >> 3) & 1) == 0) {
        z->turnSpeed = 0x5B;
        z->shadowSize = 0x190;
        z->radius = 0x118;
        z->height = 0x2BC;
        z->attack = 1;
        z->collFlags = -0x7EFD;
        z->size = 0xA;
        z->flags.w &= ~0x1000;
        z->velZ = 0;
        z->velY = 0;
        z->velX = 0;
        z->orbitAngle = 0;
        z->pathIdx = 0;
        z->flags.w = (z->flags.w & ~0x40) | 0x40000;
        ZakoAI_Type1C_Respawn_80140590(z);
        z->anim = 0;
        z->animFrame = z->animTable[0];
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    switch (z->state) {
    case 1:
        z->animFrame = z->animTable[z->anim * 2];
        z->velY += 0xE;
        z->posY += z->velY;
        if (z->homeY < z->posY) {
            z->unk8F++;
            z->posY = z->homeY;
            Obj_PlaySE_80055424(z, 0x4D);

            if (z->unk8F >= 4) {
                z->state = 2;
                z->loopSE = Sound_AddLoopEntry_8008850C(0x707C, 0x1000, &z->posX);
                return;
            }

            z->velY = z->velY / -3;
        }
        break;
    case 2:
        Zako_FollowPath_800585F0(z, 0x28, 1, 1);
        Obj_ApplyVelocity_80055510(z);
        ZakoAI_Type1C_CheckHit_8014045C(z);
        break;
    case 3:
        D_800E7860_zakoGen.live--;
        ZakoAI_Type1C_Shatter_801404FC(z);
        z->state = 4;
        Obj_Countdown_800558AC(z, 0xF0);
        Zako_DisableCollision_80051E54(z);
        z->size = 0;
        break;
    case 4:
        z->status = 1;

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            Zako_EnableCollision_80051DEC(z);
            z->size = 0xA;
            ZakoAI_Type1C_Respawn_80140590(z);
        }
        break;
    }
}
