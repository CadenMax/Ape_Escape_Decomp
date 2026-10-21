#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 start;
    u16 end;
} AnimRange;

extern void ZakoAI_Type28_InitStats_8013F3D0(Zako *);
extern void ZakoAI_Type28_InitShots_8013EDA0(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern s32 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Shadow_Draw_8001F624(void *, s16, s16, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s16, s32, s16, s32);
extern void ZakoAI_Type28_Emerge_8013F2DC(Zako *);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern s32 ZakoAI_Type28_CheckHide_8013F4A8(Zako *);
extern void ZakoAI_Type28_Attack_8013F36C(Zako *);
extern void ZakoAI_Type28_SpawnEffect_8013F220(Zako *);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void ZakoAI_Type28_HitReaction_8013F24C(Zako *);

void ZakoAI_Type28_Update_8013F504(Zako *z) {
    s32 state;
    s32 anim;

    if (!((z->flags.w >> 3) & 1)) {
        ZakoAI_Type28_InitStats_8013F3D0(z);
        z->shadowSize = 0x64;
        z->size = 0;
        z->countdown = 0;
        z->flags.w = z->flags.w & ~1;
        ZakoAI_Type28_InitShots_8013EDA0(z);
        z->flags.w = z->flags.w | 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    state = z->state;
    switch (state) {
    case 1:
        z->size = 0;
        Shadow_Draw_8001F624(&z->posX, (s16) Zako_GetGroundY_80056C78(z, 0, 0, 0), z->shadowSize, z->groundTilt);

        if ((Obj_Countdown_800558AC(z, -1) == 0) &&
            (Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, 0x5DC) == 0)) {
            ZakoAI_Type28_Emerge_8013F2DC(z);
            z->size = 0xE;
            Zako_EnableCollision_80051DEC(z);
        }
        break;
    case 3:
        Zako_TurnToPlayer_8005698C(z);
        anim = z->anim;
        if (z->animFrame >= ((AnimRange *)z->animTable)[anim].end) {
            if (anim == 1) {
                z->anim = 4;
                z->animFrame = ((AnimRange *)z->animTable)[4].start;
            } else {
                z->state = 4;
                z->anim = state;
                z->animFrame = ((AnimRange *)z->animTable)[3].start;
                z->unk8F = 0;
            }
        }
        break;
    case 4:
        if (ZakoAI_Type28_CheckHide_8013F4A8(z) == 0) {
            if (z->animFrame == ((AnimRange *)z->animTable)[z->anim].start + 0x14) {
                ZakoAI_Type28_Attack_8013F36C(z);
            }

            if (z->unk8F >= 3) {
                z->state = 6;
                z->anim = 0;
                z->animFrame = ((AnimRange *)z->animTable)[0].start;
                ZakoAI_Type28_SpawnEffect_8013F220(z);
            }
        }
        break;
    case 6:
        Zako_DisableCollision_80051E54(z);

        if (z->animFrame >= ((AnimRange *)z->animTable)[z->anim].end) {
            z->state = 1;
            z->anim = 1;
            z->animFrame = ((AnimRange *)z->animTable)[1].start;
            ZakoAI_Type28_SpawnEffect_8013F220(z);
            Obj_Countdown_800558AC(z, 0x3C);
        }
        break;
    }

    ZakoAI_Type28_HitReaction_8013F24C(z);
}
