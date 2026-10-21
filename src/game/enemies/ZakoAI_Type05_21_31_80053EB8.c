#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} Anim;

extern u16 D_800AE9D0_rand1;

extern void ZakoAI_Type05_21_31_Init_80053E1C(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern s32 ZakoAI_Type05_21_31_CheckHit_80053C34(Zako *);
extern s32 Zako_MoveToPoint_80055738(Zako *, s32, s32, s32, s32);
extern void Zako_WalkSnap_80055480(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 ZakoAI_Type05_21_31_SpotPlayer_80053D08(Zako *, s32);
extern void ZakoAI_Type05_21_31_EnterCharge_80053CD4(Zako *);
extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type05_21_31_Accelerate_80053A8C(Zako *);
extern void Zako_SetVelTowardPlayer_80053B64(Zako *, s32);
extern void ZakoAI_Type05_21_31_Spin_80053A3C(Zako *, s32);
extern void ZakoAI_Type05_21_31_ChargeSE_800539D4(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern void ZakoAI_Type05_21_31_EnterSpinDown_80053E04(Zako *);
extern s16 Zako_WalkOnGround_80056364(Zako *, s32);
extern void ZakoAI_Type05_21_31_UpdateHitSphere_80053AE0(Zako *);
extern void ZakoAI_Type05_21_31_EnterReturnHome_80053BF8(Zako *);

// The handler for zako types 0x05, 0x21, 0x31: D_800AF430_zakoHandlers[0x05], [0x21], [0x31] all point here.
void ZakoAI_Type05_21_31_80053EB8(Zako *o) {
    u16 r;
    u16 t;

    if (!((o->flags.w >> 3) & 1)) {
        ZakoAI_Type05_21_31_Init_80053E1C(o);
        o->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(o, o->radius);

    if (ZakoAI_Type05_21_31_CheckHit_80053C34(o) != 0)
        return;

    switch (o->state) {
    case 1:
        if (Zako_MoveToPoint_80055738(o, o->homeX, (s16)o->posY, o->homeZ, 8) != 0) {
            o->state = 9;
            o->anim = 3;
            o->animFrame = ((Anim *)o->animTable)[o->anim].start;
            o->flags.w &= ~0x1000;
        }

        Zako_WalkSnap_80055480(o);
        break;
    case 9:
        if (o->anim == 3) {
            if (o->animFrame < ((Anim *)o->animTable)[o->anim].end)
                break;
            o->anim = 4;
            t = ((Anim *)o->animTable)[o->anim].start;
            o->unk8F = 0;
            o->animFrame = t;
            r = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = r;
            Obj_Countdown_800558AC(o, r >> 8);
            break;
        }

        if (ZakoAI_Type05_21_31_SpotPlayer_80053D08(o, 1) != 0)
            break;

        if (o->unk8F == 0) {
            o->animFrame = ((Anim *)o->animTable)[o->anim].start;
        } else if (o->animFrame == ((Anim *)o->animTable)[o->anim].end) {
            o->unk8F = 0;
            r = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = r;
            Obj_Countdown_800558AC(o, r >> 8);
        }

        if (Obj_Countdown_800558AC(o, -1) == 0)
            o->unk8F = 1;
        break;
    case 2:
        if (o->animFrame >= ((Anim *)o->animTable)[o->anim].end)
            ZakoAI_Type05_21_31_EnterCharge_80053CD4(o);
        break;
    case 3:
        Zako_SpawnEffect_80057524(o, 4, 0, 0, 0);
        ZakoAI_Type05_21_31_Accelerate_80053A8C(o);
        Zako_SetVelTowardPlayer_80053B64(o, o->unkA8 >> 3);
        ZakoAI_Type05_21_31_Spin_80053A3C(o, 1);
        ZakoAI_Type05_21_31_ChargeSE_800539D4(o);
        Zako_ClampAnimFrame_800570F4(o, ((Anim *)o->animTable)[o->anim].end);

        if (Zako_IsOutsideArea_80055390(o, 0x32) != 0)
            ZakoAI_Type05_21_31_EnterSpinDown_80053E04(o);
        else if (Zako_WalkOnGround_80056364(o, 0x40) == 0)
            o->unkA8 *= -1;
        ZakoAI_Type05_21_31_UpdateHitSphere_80053AE0(o);
        break;
    case 8:
        ZakoAI_Type05_21_31_Spin_80053A3C(o, 0);

        if (o->turnStep == 0) {
            o->state = 6;
            o->anim = 2;
            o->animFrame = ((Anim *)o->animTable)[2].end - 2;
        }
        break;
    case 6:
        o->animFrame -= 2;
        if (((Anim *)o->animTable)[o->anim].start >= o->animFrame)
            ZakoAI_Type05_21_31_EnterReturnHome_80053BF8(o);
        break;
    }
}
