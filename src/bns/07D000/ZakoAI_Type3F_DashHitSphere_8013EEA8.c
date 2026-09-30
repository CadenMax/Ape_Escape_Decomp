#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 func_8005838C(Zako *, s16 *, s32, s32);

void ZakoAI_Type3F_DashHitSphere_8013EEA8(Zako *arg0) {
    s16 sp[3];

    if (!(arg0->flags.w & 1)) {
        if (Zako_PopHitResult_8005830C(arg0, 0) == 6) {
            arg0->flags.w |= 1;
            return;
        }
        sp[0] = arg0->posX;
        sp[1] = arg0->posY - 0x190;
        sp[2] = arg0->posZ;
        arg0->hit[0] = func_8005838C(arg0, sp, 0x104, 0x201);
    }
}
