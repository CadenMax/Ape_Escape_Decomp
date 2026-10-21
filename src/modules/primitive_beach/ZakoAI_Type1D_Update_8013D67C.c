#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // animation start frame
    u16 end;                            // animation end frame
} Entry;

typedef struct Player {
    char pad0[0x24]; // 0x00
    u16 unk24; // 0x24
    u16 unk26; // 0x26
    u16 unk28; // 0x28
    u16 unk2A; // 0x2A
    u16 unk2C; // 0x2C
} Player;


extern void ZakoAI_Type1D_InitStats_8013D5FC(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_Defeat_80051F3C(Zako *);
extern void ZakoAI_Type1D_CheckHits_8013D1BC(Zako *);
extern void ZakoAI_Type1D_Wander_8013D2E0(Zako *);
extern void ZakoAI_Type1D_Strafe_8013D4AC(Zako *);
extern void ZakoAI_Type1D_NearSpikeImmune_8013D444(Zako *);
extern s32 Zako_IsSpikeInBoxXYZ_80057014(Zako *, s32);
extern void Zako_MoveTowardHome_80055694(Zako *, s16, s32);

void ZakoAI_Type1D_Update_8013D67C(Zako *z) {
    if (((z->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type1D_InitStats_8013D5FC(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (z->kbMode != 0) {
        if (((z->flags.w >> 10) & 1) == 0) {
            z->flags.w = (z->flags.w & ~0xC00000) | 0x400000;
            z->rotX = (z->rotX + 0x1B8) % 0x1000;
        } else {
            z->flags.w &= ~0xC00000;
        }

        return;
    }

    if ((z->flags.w >> 20) & 1) {
        z->flags.w &= ~0x100000;
        Obj_PlaySE_80055424(z, 0x15);
        Zako_Defeat_80051F3C(z);
    }

    ZakoAI_Type1D_CheckHits_8013D1BC(z);

    switch (z->state) {
    case 1:
        ZakoAI_Type1D_Wander_8013D2E0(z);
        break;
    case 2:
        ZakoAI_Type1D_Strafe_8013D4AC(z);
        break;
    case 3:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 4;
            z->anim = 2;
            z->animFrame = ((Entry *)z->animTable)[2].start;
        }
        break;
    case 4:
        ZakoAI_Type1D_NearSpikeImmune_8013D444(z);

        if (Zako_IsSpikeInBoxXYZ_80057014(z, 0x200) == 0) {
            z->state = 5;
            z->anim = 3;
            z->animFrame = ((Entry *)z->animTable)[3].start;
            z->flags.w &= ~0x80;
            z->height = 0x3C;
        }
        break;
    case 5:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 1;
            z->anim = 0;
            z->animFrame = ((Entry *)z->animTable)[0].start;
            Zako_MoveTowardHome_80055694(z, z->unkA8, 0x400);
        }
        break;
    }
}
