#include "ctx.h"
#include "zako.h"

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphereAttack800_8005838C(Zako *, s16 *, s32, s32);

void ZakoAI_Type3F_DashHitSphere_8013EEA8(Zako *z) {
    s16 pos[3];

    if (!(z->flags.w & 1)) {
        if (Zako_PopHitResult_8005830C(z, 0) == 6) {
            z->flags.w |= 1;
            return;
        }

        pos[0] = z->posX;
        pos[1] = z->posY - 0x190;
        pos[2] = z->posZ;
        z->hit[0] = Zako_AddHitSphereAttack800_8005838C(z, pos, 0x104, 0x201);
    }
}
