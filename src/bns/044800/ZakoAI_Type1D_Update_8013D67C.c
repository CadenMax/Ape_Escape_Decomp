#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Player {
    /* 0x00 */ char pad0[0x24];
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u16 unk26;
    /* 0x28 */ u16 unk28;
    /* 0x2A */ u16 unk2A;
    /* 0x2C */ u16 unk2C;
} Player;


extern void ZakoAI_Type1D_InitStats_8013D5FC(Zako *);
extern void func_80058154(Zako *, s16);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_Defeat_80051F3C(Zako *);
extern void ZakoAI_Type1D_CheckHits_8013D1BC(Zako *);
extern void ZakoAI_Type1D_Wander_8013D2E0(Zako *);
extern void ZakoAI_Type1D_Strafe_8013D4AC(Zako *);
extern void func_8013D444(Zako *);
extern s32 Zako_IsSpikeInBoxXYZ_80057014(Zako *, s32);
extern void Zako_MoveTowardHome_80055694(Zako *, s16, s32);

void ZakoAI_Type1D_Update_8013D67C(Zako *arg0) {
    if (((arg0->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type1D_InitStats_8013D5FC(arg0);
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    if (arg0->kbMode != 0) {
        if (((arg0->flags.w >> 10) & 1) == 0) {
            arg0->flags.w = (arg0->flags.w & ~0xC00000) | 0x400000;
            arg0->rotX = (arg0->rotX + 0x1B8) % 0x1000;
        } else {
            arg0->flags.w &= ~0xC00000;
        }
        return;
    }
    if ((arg0->flags.w >> 20) & 1) {
        arg0->flags.w &= ~0x100000;
        Obj_PlaySE_80055424(arg0, 0x15);
        Zako_Defeat_80051F3C(arg0);
    }
    ZakoAI_Type1D_CheckHits_8013D1BC(arg0);
    switch (arg0->state) {
    case 1:
        ZakoAI_Type1D_Wander_8013D2E0(arg0);
        break;
    case 2:
        ZakoAI_Type1D_Strafe_8013D4AC(arg0);
        break;
    case 3:
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 4;
            arg0->anim = 2;
            arg0->animFrame = ((Entry *)arg0->animTable)[2].unk0;
        }
        break;
    case 4:
        func_8013D444(arg0);
        if (Zako_IsSpikeInBoxXYZ_80057014(arg0, 0x200) == 0) {
            arg0->state = 5;
            arg0->anim = 3;
            arg0->animFrame = ((Entry *)arg0->animTable)[3].unk0;
            arg0->flags.w &= ~0x80;
            arg0->viewRadius = 0x3C;
        }
        break;
    case 5:
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 1;
            arg0->anim = 0;
            arg0->animFrame = ((Entry *)arg0->animTable)[0].unk0;
            Zako_MoveTowardHome_80055694(arg0, arg0->unkA8, 0x400);
        }
        break;
    }
}
