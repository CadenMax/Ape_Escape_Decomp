#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type05_21_31_EnterCharge_80053CD4(Zako *);
extern s16 rcos(s16);
extern s16 rsin(s16);

// ZakoAI types 0x05/0x21/0x31: if the player is inside the home area enter state 2 (arg1) or state 3 facing the player; SE 0x6F/0x63
s32 ZakoAI_Type05_21_31_SpotPlayer_80053D08(Zako *z, s32 delayCharge) {
    if (Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, z->areaRadius) != 0) {
        return 0;
    }

    if (delayCharge != 0) {
        z->state = 2;
        z->anim = 5;
        z->animFrame = z->animTable[10];
    } else {
        ZakoAI_Type05_21_31_EnterCharge_80053CD4(z);
        z->heading = Math_AngleXZ_80046360(D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ);
        z->dir.vx = rcos(z->heading);
        z->dir.vz = rsin(z->heading);
    }

    if ((z->flags.b[3] & 3) == 2) {
        Obj_PlaySE_80055424(z, 0x6F);
    } else {
        Obj_PlaySE_80055424(z, 0x63);
    }

    z->flags.w &= ~0x1000;
    return 1;
}
