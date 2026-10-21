#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type00_GrabPoint_8013F300(Zako *, s16 *);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void VectorNormalSS(s16 *, s16 *);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 ZakoAI_Type00_IsSpikeInGrab_8013F3A4(Zako *);
extern void ZakoAI_Type00_FlapSE_8013F100(Zako *);

// arg1..arg3 are never read; the only caller (Update) passes z alone
void ZakoAI_Type00_Swoop_8013F484(Zako *z, s16 arg1, s16 arg2, s16 arg3) {
    s16 dir[3];
    s16 grab[3];
    s32 groundY;
    s32 targetY;
    s32 dy;

    ZakoAI_Type00_GrabPoint_8013F300(z, grab);
    groundY = Zako_GetGroundY_80056C78(z, 0, 0, 0);
    targetY = groundY + 0x1F4;
    dy = (targetY - z->posY) >> 2;
    if (dy >= 0x33) {
        dy = 0x32;
    }

    z->velY = dy;
    dir[0] = z->scaleX - grab[0];
    dir[1] = 0;
    dir[2] = z->scaleZ - grab[2];
    if (dir[0] * dir[0] + dir[2] * dir[2] >= 0xE11) {
        VectorNormalSS(dir, dir);
        z->velX = (dir[0] * 15) >> 10;
        z->velZ = (dir[2] * 15) >> 10;
    } else {
        z->velX = dir[0];
        z->velZ = dir[2];
    }

    Obj_ApplyVelocity_80055510(z);

    if (ZakoAI_Type00_IsSpikeInGrab_8013F3A4(z) != 0) {
        z->state = 4;
        z->orbitAngle = 0;
        z->flags.w |= 1;
    } else if (groundY < z->posY - 0x1B4) {
        z->state = 4;
        z->flags.w &= ~1;
    }

    ZakoAI_Type00_FlapSE_8013F100(z);
}
