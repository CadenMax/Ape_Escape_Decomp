#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern void Zako_ChasePlayer_80055C20(Zako *, s32);
extern void ZakoAI_Type3E_SetVelY_801405F8(Zako *, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);

void ZakoAI_Type3E_ChasePlayer_80140684(Zako *z) {
    s32 y;
    Zako_ChasePlayer_80055C20(z, 0x12);
    y = z->posY + 0x100;
    ZakoAI_Type3E_SetVelY_801405F8(z, (D_800EC2C8_playerPosY - y) >> 3, 0x32);
    Obj_ApplyVelocity_80055510(z);
}
