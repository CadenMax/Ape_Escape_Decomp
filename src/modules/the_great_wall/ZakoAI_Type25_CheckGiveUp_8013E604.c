#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern s32 Math_InSquareXZ_80056E9C(s32, s32, s32);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void ZakoAI_Type25_StartOrbit_8013E5C4(Zako *);

s32 ZakoAI_Type25_CheckGiveUp_8013E604(Zako *z) {
    Player *p;

    if (Math_InSquareXZ_80056E9C(z->posX - z->homeX, z->posZ - z->homeZ, z->areaRadius + 0x400) != 0) {
        p = &D_800EC2A0_player;
        if (Zako_GetGroundY_80056C78(z, 0, 0, 0) >= p->posY) {
            if (z->homeY < p->posY) {
                return 0;
            }
        }
    }

    ZakoAI_Type25_StartOrbit_8013E5C4(z);
    return 1;
}
