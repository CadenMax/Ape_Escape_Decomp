#include "ctx.h"
#include "zako.h"

typedef struct UnkE7890 {
    char pad0[0x1A];
    s8 unk1A;
    char pad1B[1];
    s8 unk1C;
} UnkE7890;

extern UnkE7890 D_800E7890_zakoCtl;

extern void func_80058154(Zako *, s16);
extern void Zako_OrbitPoint_80056258(Zako *, s16, s16, s16, s32);
extern s32 Zako_IsSpikeInBoxXYZ_80057014(Zako *, s32);
extern s32 Zako_StepSpeedRamp_80056DE4(Zako *, s32, s16, s16);

void ZakoAI_Type32_Update_8013EAF8(Zako *z) {
    u8 state;

    if (!((z->flags.w >> 3) & 1)) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x5B;
        z->unkA8 = 0;
        z->unk8F = 0;
        z->anim = 0;
        z->flags.w |= 0x10000;
        z->animFrame = *z->animTable;
        z->flags.w |= 8;
    }
    func_80058154(z, z->radius);
    Zako_OrbitPoint_80056258(z, z->homeX, z->homeZ, z->areaRadius, (z->unkA8 >> 3) + 4);
    state = z->state;
    switch (state) {
    case 1:
        if (Zako_IsSpikeInBoxXYZ_80057014(z, 0x15E) != 0) {
            z->state = 2;
        }
        break;
    case 2:
        if (Zako_StepSpeedRamp_80056DE4(z, 0x14, D_800E7890_zakoCtl.unk1A + 0x50, -6 - D_800E7890_zakoCtl.unk1C) != 0) {
            z->unkA8 = 0;
            z->state = 1;
        }
        break;
    }
}
