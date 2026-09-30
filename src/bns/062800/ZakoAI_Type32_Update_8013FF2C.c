#include "ctx.h"
#include "zako.h"

typedef struct UnkE7890 {
    char pad00[0x1A];
    s8 unk1A;
    char pad1B[1];
    s8 unk1C;
} UnkE7890;

extern UnkE7890 D_800E7890_zakoCtl;

extern void func_80058154(Zako *, s16);
extern void Zako_OrbitPoint_80056258(Zako *, s16, s16, s16, s32);
extern s32 Zako_IsSpikeInBoxXYZ_80057014(Zako *, s32);
extern s32 Zako_StepSpeedRamp_80056DE4(Zako *, s32, s16, s16);

void ZakoAI_Type32_Update_8013FF2C(Zako *arg0) {
    if (((arg0->flags.w >> 3) & 1) == 0) {
        arg0->shadowSize = 0x32;
        arg0->turnSpeed = 0x5B;
        arg0->unkA8 = 0;
        arg0->unk8F = 0;
        arg0->anim = 0;
        arg0->flags.w |= 0x10000;
        arg0->animFrame = *arg0->animTable;
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    Zako_OrbitPoint_80056258(arg0, arg0->homeX, arg0->homeZ, arg0->areaRadius, ((s32) (s16) arg0->unkA8 >> 3) + 4);
    switch (arg0->state) {
    case 1:
        if (Zako_IsSpikeInBoxXYZ_80057014(arg0, 0x15E) != 0) {
            arg0->state = 2;
        }
        break;
    case 2:
        if (Zako_StepSpeedRamp_80056DE4(arg0, 0x14, (s16) (D_800E7890_zakoCtl.unk1A + 0x50), (s16) (-6 - D_800E7890_zakoCtl.unk1C)) != 0) {
            arg0->unkA8 = 0;
            arg0->state = 1;
        }
        break;
    }
}
