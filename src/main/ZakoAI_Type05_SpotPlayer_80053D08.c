#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type05_EnterCharge_80053CD4(Zako *);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

// ZakoAI type 0x05: if the player is inside the home area enter state 2 (arg1) or state 3 facing the player; SE 0x6F/0x63
s32 ZakoAI_Type05_SpotPlayer_80053D08(Zako *arg0, s32 arg1) {
    if (Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->homeX, arg0->posY, arg0->homeZ, arg0->areaRadius) != 0) {
        return 0;
    }
    if (arg1 != 0) {
        arg0->state = 2;
        arg0->anim = 5;
        arg0->animFrame = arg0->animTable[10];
    } else {
        ZakoAI_Type05_EnterCharge_80053CD4(arg0);
        arg0->heading = Math_AngleXZ_80046360(D_800EC2A0_player.posX - arg0->posX, D_800EC2A0_player.posZ - arg0->posZ);
        arg0->dir.vx = func_8002FC40(arg0->heading);
        arg0->dir.vz = func_8002FB70(arg0->heading);
    }
    if ((arg0->flags.b[3] & 3) == 2) {
        Obj_PlaySE_80055424(arg0, 0x6F);
    } else {
        Obj_PlaySE_80055424(arg0, 0x63);
    }
    arg0->flags.w &= ~0x1000;
    return 1;
}
