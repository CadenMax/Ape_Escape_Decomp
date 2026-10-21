#include "ctx.h"
#include "zako.h"

extern void Zako_EmptyStub_80058154(Zako *, s32);
extern void Zako_OrbitPoint_80056258(Zako *, s32, s32, s32, s32);
extern s32 Zako_IsSpikeInBoxXYZ_80057014(Zako *, s32);
extern s32 Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);

// ZAKO type 0x32 (level 4 / 33): circles home; when Spike is inside its box (0x15E) and its search range it speeds up once (unkA8 up to 0xA0, orbit step (unkA8 >> 3) + 4) and slows back to 0, then waits for him again.
void ZakoAI_Type32_Update_801411B8(Zako *z) {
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
    Zako_OrbitPoint_80056258(z, z->homeX, z->homeZ, z->areaRadius,
                  (((s32) (u16) z->unkA8 << 16) >> 19) + 4);

    switch (z->state) {
    case 1:
        if (Zako_IsSpikeInBoxXYZ_80057014(z, 0x15E) != 0) {
            z->state = 2;
        }
        break;
    case 2:
        if (Zako_StepSpeedRamp_80056DE4(z, 0x14, 0x50, -6) != 0) {
            z->unkA8 = 0;
            z->state = 1;
        }
        break;
    }
}
