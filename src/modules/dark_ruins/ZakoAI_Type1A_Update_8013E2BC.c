#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Entry;

typedef struct {
    s32 hitState;                       // +0x00 of D_801413F0_type20Stack: 0 none, 1 a segment was hit, 2 a segment was knocked out
    s32 hitCooldown;                    // +0x04 of D_801413F0_type20Stack: frames during which segment hits are ignored
    s32 dropVel;                        // +0x08 of D_801413F0_type20Stack: fall speed of the segments above a knocked-out one (+4 per frame; reversed to -dropVel/4 each time dropOffset reaches 0x118)
    s32 dropOffset;                     // +0x0C of D_801413F0_type20Stack: y offset of the segments above the knocked-out one, up to 0x118 (one segment)
    s32 hitSegment;                     // +0x10 of D_801413F0_type20Stack: segment number (Zako.unk8F) of the segment hit last
} State;

extern Zako D_800E6A20_zako[];
extern State D_801413F0_type20Stack;

extern void ZakoAI_Type1A_SetHeading_8013E22C(Zako *, Zako *);
extern void ZakoAI_Type1A_Die_8013DE6C(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern void ZakoAI_Type1A_CheckHit_8013E020(Zako *);
extern void ZakoAI_Type1A_Fire_8013DF40(Zako *);
extern void ZakoAI_Type1A_ApplyStackState_8013E1A0(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);

// ZAKO type 0x1A (D_800AF430_zakoHandlers[0x1A] and [0x2B]: both main-EXE table slots hold 0x8013E2BC): one segment of the type-0x20 stack; spins with it and fires shots (D_80141418_type1AShots, 32 x 0x14).
void ZakoAI_Type1A_Update_8013E2BC(Zako *obj) {
    Zako *o = &D_800E6A20_zako[obj->parent];
    u32 f;

    if (!((obj->flags.w >> 3) & 1)) {
        obj->turnSpeed = 0x16;
        obj->size = 0x10;
        obj->life = 0x12;
        obj->radius = 0x8C;
        obj->height = 0x118;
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
        obj->animFrame = ((Entry *)obj->animTable)[0].start;
        obj->flags.w |= 8;
    }

    if (obj->kbMode != 0) {
        return;
    }

    if ((obj->flags.w >> 20) & 1) {
        ZakoAI_Type1A_Die_8013DE6C(obj);
        return;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);
    ZakoAI_Type1A_CheckHit_8013E020(obj);

    switch (obj->state) {
    case 1:
        if (o->state == 2) {
            obj->state = o->state;
            obj->anim = 1;
            obj->animFrame = ((Entry *)obj->animTable)[1].start;
        }
        break;
    case 2:
        if (o->state == 3) {
            obj->state = o->state;
            obj->anim = 2;
            obj->animFrame = ((Entry *)obj->animTable)[2].start;
        }
        break;
    case 3:
        ZakoAI_Type1A_SetHeading_8013E22C(obj, o);
        ZakoAI_Type1A_Fire_8013DF40(obj);

        if (D_801413F0_type20Stack.hitState != 0) {
            ZakoAI_Type1A_ApplyStackState_8013E1A0(obj);
        }
        break;
    case 4:
        Zako_ClampAnimFrame_800570F4(obj, ((Entry *)obj->animTable)[obj->anim].end);
        ZakoAI_Type1A_SetHeading_8013E22C(obj, o);
        ZakoAI_Type1A_Fire_8013DF40(obj);

        if (D_801413F0_type20Stack.hitState != 1) {
            ZakoAI_Type1A_ApplyStackState_8013E1A0(obj);
        }
        break;
    case 5:
        ZakoAI_Type1A_Fire_8013DF40(obj);

        if (D_801413F0_type20Stack.hitSegment < obj->unk8F) {
            obj->posY = obj->homeY + D_801413F0_type20Stack.dropOffset;
        }

        if (D_801413F0_type20Stack.hitState == 0) {
            obj->state = 3;
            obj->anim = 2;
            obj->animFrame = ((Entry *)obj->animTable)[2].start;
        }
        break;
    }
}
