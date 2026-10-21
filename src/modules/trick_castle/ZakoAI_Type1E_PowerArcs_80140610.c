#include "ctx.h"
#include "zako.h"

extern s32 D_80145D24_type1EPowerTimer;
extern s16 D_80145D30_type1EArcPoint[3];

extern void ZakoAI_Type1E_Zigzag_80140398(s16 *arg0, s32 arg1);

void ZakoAI_Type1E_PowerArcs_80140610(Zako *z, s32 blend) {
    s32 t;
    s32 u;
    s16 *p;

    if (blend != 0) {
        t = D_80145D24_type1EPowerTimer;
        u = 30 - t;
        p = (s16 *) z->attach0;
        D_80145D30_type1EArcPoint[0] = (z->posX * t + p[0] * u) / 30;
        D_80145D30_type1EArcPoint[1] = ((z->posY - 0x15E) * t + p[1] * u) / 30;
        D_80145D30_type1EArcPoint[2] = (z->posZ * t + p[2] * u) / 30;
    } else {
        D_80145D30_type1EArcPoint[0] = z->posX;
        D_80145D30_type1EArcPoint[1] = z->posY - 0x15E;
        D_80145D30_type1EArcPoint[2] = z->posZ;
    }

    ZakoAI_Type1E_Zigzag_80140398(D_80145D30_type1EArcPoint, 0);
    ZakoAI_Type1E_Zigzag_80140398(D_80145D30_type1EArcPoint, 30);
    ZakoAI_Type1E_Zigzag_80140398(D_80145D30_type1EArcPoint, 50);
}
