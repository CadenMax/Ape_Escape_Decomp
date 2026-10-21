#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 start;
    u16 end;
} AnimRange;

extern s32 D_80140BC0_type07BackTargetOn;

extern void ZakoAI_Type07_Init_8013DA40(void);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void ZakoAI_Type07_RemoveBackTarget_8013D81C(Zako *);
extern void ZakoAI_Type07_CheckBackHit_8013D870(Zako *);
extern void ZakoAI_Type07_Walk_8013DC58(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type07_StompEffect_8013D6A4(Zako *);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type07_UpdateBackTarget_8013D918(Zako *);

// A large path walker (a mammoth with the rider's basket on its back, seen in the running game) with a collision shape and a target shape on its back (D_80140B80_type07BackCollider / D_80140BB8_type07BackTarget). Only hits on the back shape take life. The rider (type 0x1B) turns to Spike when this enters state 4 and shoots for 0x1E frames after it leaves state 4.
void ZakoAI_Type07_Update_8013DCA0(Zako *e) {
    s32 frame;
    s32 start;
    u8 idx;

    if (((e->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type07_Init_8013DA40();
        e->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(e, e->radius);

    if (e->monkeySignal == 4) {
        ZakoAI_Type07_RemoveBackTarget_8013D81C(e);
        e->monkeySignal = 0;
        return;
    }

    if (D_80140BC0_type07BackTargetOn == 0) {
        e->status = 1;
    }

    switch (e->state) {
    case 1:
        ZakoAI_Type07_CheckBackHit_8013D870(e);
        ZakoAI_Type07_Walk_8013DC58(e);

        if ((e->contact >> 28) == 11) {
            e->state = 3;
        }
        break;
    case 3:
        if (e->anim == 0) {
            e->animFrame = e->animFrame + 1;
            ZakoAI_Type07_Walk_8013DC58(e);
        } else {
            start = ((AnimRange *)e->animTable)[e->anim].start;
            frame = e->animFrame;
            if (frame == start + 0x20) {
                Obj_PlaySE_80055424(e, 0xAE);
            } else if (frame == start + 0x41) {
                ZakoAI_Type07_StompEffect_8013D6A4(e);
            }
        }

        idx = e->anim;
        if (e->animFrame >= ((AnimRange *)e->animTable)[idx].end) {
            if (idx == 0) {
                e->anim = 2;
                e->animFrame = ((AnimRange *)e->animTable)[2].start;
            } else {
                e->state = 1;
                e->anim = 0;
                e->animFrame = ((AnimRange *)e->animTable)[0].start;
            }
        }
        break;
    case 4:
        if (e->countdown & 1) {
            Zako_SetTypeModel_80052058(e, 7);
        } else {
            Zako_SetTypeModel_80052058(e, 0x81);
        }

        ZakoAI_Type07_Walk_8013DC58(e);

        if (Obj_Countdown_800558AC(e, -1) == 0) {
            Zako_SetTypeModel_80052058(e, 7);
            e->state = 1;
        }
        break;
    }

    ZakoAI_Type07_UpdateBackTarget_8013D918(e);
}
