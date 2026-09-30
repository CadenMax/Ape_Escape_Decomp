#include "ctx.h"
#include "zako.h"

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern s32 TrickCastle_BossIntroDone_8013D0C8(void);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void func_80058154(Zako *, s16);
extern void Zako_TurnToPlayer_8005698C(Zako *);

void ZakoAI_Type51_Update_80141C90(Zako *arg0) {
    if (!((arg0->flags.w >> 3) & 1)) {
        arg0->shadowSize = 0x64;
        arg0->turnSpeed = 0x5B;
        arg0->flags.w = (arg0->flags.w & ~0x1000) | 0x200;
        if (arg0->pathLen != 0) {
            Zako_WarpToPathPoint_80058658(arg0, 0);
            Zako_FacePathPoint_8005868C(arg0, 1);
        }
        arg0->anim = 0;
        arg0->animFrame = *arg0->animTable;
        arg0->flags.w |= 8;
    }
    if (TrickCastle_BossIntroDone_8013D0C8() != 0) {
        Zako_Kill_80051EB8(arg0, 0);
        return;
    }
    func_80058154(arg0, arg0->radius);
    if (arg0->pathLen == 0) {
        Zako_TurnToPlayer_8005698C(arg0);
    }
}
