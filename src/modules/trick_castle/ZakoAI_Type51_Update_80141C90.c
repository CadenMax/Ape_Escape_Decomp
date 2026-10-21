#include "ctx.h"
#include "zako.h"

extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern s32 TrickCastle_BossIntroDone_8013D0C8(void);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void Zako_TurnToPlayer_8005698C(Zako *);

void ZakoAI_Type51_Update_80141C90(Zako *z) {
    if (!((z->flags.w >> 3) & 1)) {
        z->shadowSize = 0x64;
        z->turnSpeed = 0x5B;
        z->flags.w = (z->flags.w & ~0x1000) | 0x200;

        if (z->pathLen != 0) {
            Zako_WarpToPathPoint_80058658(z, 0);
            Zako_FacePathPoint_8005868C(z, 1);
        }

        z->anim = 0;
        z->animFrame = *z->animTable;
        z->flags.w |= 8;
    }

    if (TrickCastle_BossIntroDone_8013D0C8() != 0) {
        Zako_Kill_80051EB8(z, 0);
        return;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (z->pathLen == 0) {
        Zako_TurnToPlayer_8005698C(z);
    }
}
