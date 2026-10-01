#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type09_Slide_8013D2FC(Zako *, s32, s32);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

s32 ZakoAI_Type09_SpinSlide_8013D3B4(Zako *z) {
    s32 blocked;
    s32 newHeading;
    s32 target;
    s32 diff;

    if ((z->flags.h[1] & 1) == 0) {
        blocked = (ZakoAI_Type09_Slide_8013D2FC(z, -1, 0) != 0) * 2;
    } else {
        blocked = 1;
        z->velX = 0;
        z->velZ = 0;
    }
    if (Zako_IsOutsideArea_80055390(z, 0) != 0) {
        blocked = 1;
    }
    if (blocked == 0) {
        Obj_ApplyVelocity_80055510(z);
    }
    newHeading = (z->heading + 0x16) % 0x1000;
    target = z->orbitAngle - 0x1000;
    diff = newHeading - target;
    if ((u32) (((diff + 0x800) % 0x1000) - 0x2AA) >= 0xAACU) {
        z->heading = newHeading;
        z->dir.vx = func_8002FC40((s16) newHeading);
        z->dir.vz = func_8002FB70(z->heading);
    }
    return blocked;
}
