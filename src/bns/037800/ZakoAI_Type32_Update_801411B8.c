#include "ctx.h"
#include "zako.h"

extern void func_80058154(Zako *, s32);
extern void Zako_OrbitPoint_80056258(Zako *, s32, s32, s32, s32);
extern s32 Zako_IsSpikeInBoxXYZ_80057014(Zako *, s32);
extern s32 Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);

// ZAKO type 0x32 (level 4 / 33): circles home, speeding up while Spike is inside its box.
void ZakoAI_Type32_Update_801411B8(Zako *arg0) {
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
    Zako_OrbitPoint_80056258(arg0, arg0->homeX, arg0->homeZ, arg0->areaRadius,
                  (((s32) (u16) arg0->unkA8 << 16) >> 19) + 4);
    switch (arg0->state) {
    case 1:
        if (Zako_IsSpikeInBoxXYZ_80057014(arg0, 0x15E) != 0) {
            arg0->state = 2;
        }
        break;
    case 2:
        if (Zako_StepSpeedRamp_80056DE4(arg0, 0x14, 0x50, -6) != 0) {
            arg0->unkA8 = 0;
            arg0->state = 1;
        }
        break;
    }
}
