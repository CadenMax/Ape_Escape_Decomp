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

extern u16 D_800AE9D0_rand1;
#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

extern void func_80058154(Zako *, s16);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type38_SetViewRadius_8013E970(Zako *);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void ZakoAI_Type38_Hop_8013E7CC(Zako *);
extern void ZakoAI_Type38_Flee_8013E92C(Zako *);
extern void ZakoAI_Type38_LandFX_8013E640(Zako *);
extern void ZakoAI_Type38_CheckHit_8013E9B0(Zako *);

void ZakoAI_Type38_Update_8013EA18(Zako *arg0) {
    if (((arg0->flags.w >> 3) & 1) == 0) {
        arg0->turnSpeed = 0x5B;
        arg0->shadowSize = 0x64;
        arg0->radius = 0x64;
        arg0->collFlags = -0x4000;
        arg0->life = 0xC;
        arg0->size = 6;
        arg0->drops = 1;
        arg0->weight = 7;
        arg0->unkDD = 1;
        arg0->anim = 0;
        arg0->unkA8 = 0;
        arg0->flags.w &= ~0x1000;
        arg0->animFrame = ((Entry *)arg0->animTable)[0].unk0;
        Obj_Countdown_800558AC(arg0, RND() >> 9);
        arg0->flags.w |= 8;
    }
    ZakoAI_Type38_SetViewRadius_8013E970(arg0);
    func_80058154(arg0, arg0->radius);
    if ((arg0->flags.w >> 20) & 1) {
        arg0->flags.w &= ~0x100000;
        arg0->state = 3;
    }
    switch (arg0->state) {
    case 1:
        if (Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, arg0->searchRadius) != 0) {
            arg0->state = 2;
            arg0->anim = 2;
            arg0->animFrame = ((Entry *)arg0->animTable)[2].unk0;
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0 && arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            if (arg0->anim == 0) {
                arg0->anim = 1;
                arg0->animFrame = ((Entry *)arg0->animTable)[1].unk0;
            } else {
                arg0->anim = 0;
                arg0->animFrame = ((Entry *)arg0->animTable)[0].unk0;
                Obj_Countdown_800558AC(arg0, (RND() >> 9) + 10);
            }
        }
        break;
    case 2:
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 3;
            arg0->anim = 3;
            arg0->animFrame = ((Entry *)arg0->animTable)[3].unk0;
        }
        break;
    case 3:
        ZakoAI_Type38_Hop_8013E7CC(arg0);
        break;
    case 4:
        ZakoAI_Type38_Flee_8013E92C(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 3;
        }
        break;
    case 5:
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 1;
            arg0->anim = 0;
            arg0->animFrame = ((Entry *)arg0->animTable)[0].unk0;
            Obj_Countdown_800558AC(arg0, RND() >> 9);
        }
        break;
    }
    ZakoAI_Type38_LandFX_8013E640(arg0);
    ZakoAI_Type38_CheckHit_8013E9B0(arg0);
}
