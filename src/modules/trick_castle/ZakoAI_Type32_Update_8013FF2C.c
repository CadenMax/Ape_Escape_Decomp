#include "ctx.h"
#include "zako.h"

extern ZakoCtl D_800E7890_zakoCtl;

extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void Zako_OrbitPoint_80056258(Zako *, s16, s16, s16, s32);
extern s32 Zako_IsSpikeInBoxXYZ_80057014(Zako *, s32);
extern s32 Zako_StepSpeedRamp_80056DE4(Zako *, s32, s16, s16);

void ZakoAI_Type32_Update_8013FF2C(Zako *z) {
    if (((z->flags.w >> 3) & 1) == 0) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x5B;
        z->unkA8 = 0;
        z->unk8F = 0;
        z->anim = 0;
        z->flags.w |= 0x10000;
        z->animFrame = *z->animTable;
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    Zako_OrbitPoint_80056258(z, z->homeX, z->homeZ, z->areaRadius, ((s32) (s16) z->unkA8 >> 3) + 4);

    switch (z->state) {
    case 1:
        if (Zako_IsSpikeInBoxXYZ_80057014(z, 0x15E) != 0) {
            z->state = 2;
        }
        break;
    case 2:
        if (Zako_StepSpeedRamp_80056DE4(z, 0x14, (s16) (D_800E7890_zakoCtl.value1 + 0x50), (s16) (-6 - D_800E7890_zakoCtl.value2)) != 0) {
            z->unkA8 = 0;
            z->state = 1;
        }
        break;
    }
}
