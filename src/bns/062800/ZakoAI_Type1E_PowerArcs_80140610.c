#include "ctx.h"
#include "zako.h"

extern s32 D_80145D24_type1EPowerTimer;
extern s16 D_80145D30_type1EArcPoint[3];

extern void ZakoAI_Type1E_Zigzag_80140398(s16 *arg0, s32 arg1);

void ZakoAI_Type1E_PowerArcs_80140610(Zako *arg0, s32 arg1) {
    s32 t;
    s32 u;
    s16 *p;

    if (arg1 != 0) {
        t = D_80145D24_type1EPowerTimer;
        u = 30 - t;
        p = (s16 *) arg0->attach0;
        D_80145D30_type1EArcPoint[0] = (arg0->posX * t + p[0] * u) / 30;
        D_80145D30_type1EArcPoint[1] = ((arg0->posY - 0x15E) * t + p[1] * u) / 30;
        D_80145D30_type1EArcPoint[2] = (arg0->posZ * t + p[2] * u) / 30;
    } else {
        D_80145D30_type1EArcPoint[0] = arg0->posX;
        D_80145D30_type1EArcPoint[1] = arg0->posY - 0x15E;
        D_80145D30_type1EArcPoint[2] = arg0->posZ;
    }
    ZakoAI_Type1E_Zigzag_80140398(D_80145D30_type1EArcPoint, 0);
    ZakoAI_Type1E_Zigzag_80140398(D_80145D30_type1EArcPoint, 30);
    ZakoAI_Type1E_Zigzag_80140398(D_80145D30_type1EArcPoint, 50);
}
