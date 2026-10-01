#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} State;

extern Zako D_800E6A20_zako[];
extern State D_801413F0_type20Stack;

extern void ZakoAI_Type1A_SetHeading_8013E22C(Zako *, Zako *);
extern void ZakoAI_Type1A_Die_8013DE6C(Zako *);
extern void func_80058154(Zako *, s32);
extern void ZakoAI_Type1A_CheckHit_8013E020(Zako *);
extern void ZakoAI_Type1A_Fire_8013DF40(Zako *);
extern void ZakoAI_Type1A_ApplyStackState_8013E1A0(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);

// ZAKO type 0x1A (D_800AF430_zakoHandlers[0x1A] and [0x2B]): one segment of the type-0x20 stack; spins with it and fires shots (D_80141418_type1AShots, 32 x 0x14).
void ZakoAI_Type1A_Update_8013E2BC(Zako *obj) {
    Zako *o = &D_800E6A20_zako[obj->parent];
    u32 f;

    if (!((obj->flags.w >> 3) & 1)) {
        obj->turnSpeed = 0x16;
        obj->size = 0x10;
        obj->life = 0x12;
        obj->radius = 0x8C;
        obj->viewRadius = 0x118;
        obj->shadowSize = 0;
        obj->drops = 0;
        obj->flags.w &= ~0x1000;
        obj->flags.w |= 0x200000;
        obj->life = 0xC;
        f = obj->flags.w;
        f &= ~0x80000;
        f |= (obj->unk8F & 1) << 19;
        obj->flags.w = f;
        ZakoAI_Type1A_SetHeading_8013E22C(obj, o);
        obj->state = 1;
        obj->anim = 0;
        obj->animFrame = ((Entry *)obj->animTable)[0].unk0;
        obj->flags.w |= 8;
    }
    if (obj->kbMode != 0) {
        return;
    }
    if ((obj->flags.w >> 20) & 1) {
        ZakoAI_Type1A_Die_8013DE6C(obj);
        return;
    }
    func_80058154(obj, obj->radius);
    ZakoAI_Type1A_CheckHit_8013E020(obj);
    switch (obj->state) {
    case 1:
        if (o->state == 2) {
            obj->state = o->state;
            obj->anim = 1;
            obj->animFrame = ((Entry *)obj->animTable)[1].unk0;
        }
        break;
    case 2:
        if (o->state == 3) {
            obj->state = o->state;
            obj->anim = 2;
            obj->animFrame = ((Entry *)obj->animTable)[2].unk0;
        }
        break;
    case 3:
        ZakoAI_Type1A_SetHeading_8013E22C(obj, o);
        ZakoAI_Type1A_Fire_8013DF40(obj);
        if (D_801413F0_type20Stack.unk0 != 0) {
            ZakoAI_Type1A_ApplyStackState_8013E1A0(obj);
        }
        break;
    case 4:
        Zako_ClampAnimFrame_800570F4(obj, ((Entry *)obj->animTable)[obj->anim].unk2);
        ZakoAI_Type1A_SetHeading_8013E22C(obj, o);
        ZakoAI_Type1A_Fire_8013DF40(obj);
        if (D_801413F0_type20Stack.unk0 != 1) {
            ZakoAI_Type1A_ApplyStackState_8013E1A0(obj);
        }
        break;
    case 5:
        ZakoAI_Type1A_Fire_8013DF40(obj);
        if (D_801413F0_type20Stack.unk10 < obj->unk8F) {
            obj->posY = obj->homeY + D_801413F0_type20Stack.unkC;
        }
        if (D_801413F0_type20Stack.unk0 == 0) {
            obj->state = 3;
            obj->anim = 2;
            obj->animFrame = ((Entry *)obj->animTable)[2].unk0;
        }
        break;
    }
}
