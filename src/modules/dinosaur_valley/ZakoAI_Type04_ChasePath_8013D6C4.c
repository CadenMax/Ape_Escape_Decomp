#include "ctx.h"
#include "zako.h"

extern void Zako_FollowPath_800585F0(Zako *, s16, s32, s8);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s16 Zako_IsNearPathPoint_8005848C(Zako *, u8 *, s16, u8);

s16 ZakoAI_Type04_ChasePath_8013D6C4(Zako *z, s16 speed, s16 range, s8 use3D) {
    Zako_FollowPath_800585F0(z, speed, 0, use3D);
    Obj_ApplyVelocity_80055510(z);
    return Zako_IsNearPathPoint_8005848C(z, (u8 *)&z->posX, range, z->pathIdx);
}
