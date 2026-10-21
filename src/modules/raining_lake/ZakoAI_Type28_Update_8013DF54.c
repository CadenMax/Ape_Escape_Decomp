#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} AnimEntry;

extern void ZakoAI_Type28_InitStats_8013DE20(void);
extern void ZakoAI_Type28_InitShots_8013D7C8(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Shadow_Draw_8001F624(s32 *, s16, s16, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s16, s32, s16, s32);
extern void ZakoAI_Type28_StartEmerge_8013DD2C(Zako *);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern s32 ZakoAI_Type28_CheckShotHit_8013DEF8(Zako *);
extern void ZakoAI_Type28_Fire_8013DDBC(Zako *);
extern void ZakoAI_Type28_SpawnEffect_8013DC70(Zako *);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void ZakoAI_Type28_CheckSpikeHit_8013DC9C(Zako *);

// Type 0x28 hides (size 0, shadow only) until its countdown ends and Spike comes within 0x5DC of home. It then emerges facing him and calls Fire three times (anim 3 frame start + 0x14): the first launches one lobbed shot with SE 0x4B, the other two only play SE 0x48. It hides again after the third call, or at once on contact kind 6 (ZakoAI_Type28_CheckShotHit).
void ZakoAI_Type28_Update_8013DF54(Zako *z) {
    s32 anim;
    s32 state;

    if (!((z->flags.w >> 3) & 1)) {
        ZakoAI_Type28_InitStats_8013DE20();
        z->shadowSize = 0x64;
        z->size = 0;
        z->countdown = 0;
        z->flags.w = z->flags.w & ~1;
        ZakoAI_Type28_InitShots_8013D7C8(z);
        z->flags.w = z->flags.w | 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    state = z->state;
    switch (state) {
    case 1:
        z->size = 0;
        Shadow_Draw_8001F624(&z->posX, Zako_GetGroundY_80056C78(z, 0, 0, 0), z->shadowSize, z->groundTilt);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            if (Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, 0x5DC) == 0) {
                ZakoAI_Type28_StartEmerge_8013DD2C(z);
                z->size = 0xE;
                Zako_EnableCollision_80051DEC(z);
            }
        }
        break;
    case 3:
        Zako_TurnToPlayer_8005698C(z);
        anim = z->anim;
        if (z->animFrame >= ((AnimEntry *)z->animTable)[anim].end) {
            if (anim == 1) {
                z->anim = 4;
                z->animFrame = ((AnimEntry *)z->animTable)[4].start;
            } else {
                z->state = 4;
                z->anim = state;
                z->animFrame = ((AnimEntry *)z->animTable)[state].start;
                z->unk8F = 0;
            }
        }
        break;
    case 4:
        if (ZakoAI_Type28_CheckShotHit_8013DEF8(z) == 0) {
            if (z->animFrame == ((AnimEntry *)z->animTable)[z->anim].start + 0x14) {
                ZakoAI_Type28_Fire_8013DDBC(z);
            }

            if (z->unk8F >= 3) {
                z->state = 6;
                z->anim = 0;
                z->animFrame = ((AnimEntry *)z->animTable)[0].start;
                ZakoAI_Type28_SpawnEffect_8013DC70(z);
            }
        }
        break;
    case 6:
        Zako_DisableCollision_80051E54(z);

        if (z->animFrame >= ((AnimEntry *)z->animTable)[z->anim].end) {
            z->state = 1;
            z->anim = 1;
            z->animFrame = ((AnimEntry *)z->animTable)[1].start;
            ZakoAI_Type28_SpawnEffect_8013DC70(z);
            Obj_Countdown_800558AC(z, 0x3C);
        }
        break;
    }

    ZakoAI_Type28_CheckSpikeHit_8013DC9C(z);
}
