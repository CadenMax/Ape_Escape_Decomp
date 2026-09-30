#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 start;
    u16 end;
} AnimRange;

extern void ZakoAI_Type28_InitStats_8013F3D0(Zako *);
extern void ZakoAI_Type28_InitShots_8013EDA0(Zako *);
extern void func_80058154(Zako *, s16);
extern s32 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Shadow_Draw_8001F624(void *, s16, s16, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s16, s32, s16, s32);
extern void ZakoAI_Type28_Emerge_8013F2DC(Zako *);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern s32 ZakoAI_Type28_CheckHide_8013F4A8(Zako *);
extern void ZakoAI_Type28_Attack_8013F36C(Zako *);
extern void ZakoAI_Type28_SpawnFx_8013F220(Zako *);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void ZakoAI_Type28_HitReaction_8013F24C(Zako *);

void ZakoAI_Type28_Update_8013F504(Zako *arg0) {
    s32 temp_s1;
    s32 idx;

    if (!((arg0->flags.w >> 3) & 1)) {
        ZakoAI_Type28_InitStats_8013F3D0(arg0);
        arg0->shadowSize = 0x64;
        arg0->size = 0;
        arg0->countdown = 0;
        arg0->flags.w = arg0->flags.w & ~1;
        ZakoAI_Type28_InitShots_8013EDA0(arg0);
        arg0->flags.w = arg0->flags.w | 8;
    }
    func_80058154(arg0, arg0->radius);
    temp_s1 = arg0->state;
    switch (temp_s1) {
    case 1:
        arg0->size = 0;
        Shadow_Draw_8001F624(&arg0->posX, (s16) Zako_GetGroundY_80056C78(arg0, 0, 0, 0), arg0->shadowSize, arg0->groundTilt);
        if ((Obj_Countdown_800558AC(arg0, -1) == 0) &&
            (Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->homeX, arg0->posY, arg0->homeZ, 0x5DC) == 0)) {
            ZakoAI_Type28_Emerge_8013F2DC(arg0);
            arg0->size = 0xE;
            Zako_EnableCollision_80051DEC(arg0);
        }
        break;
    case 3:
        Zako_TurnToPlayer_8005698C(arg0);
        idx = arg0->anim;
        if (arg0->animFrame >= ((AnimRange *)arg0->animTable)[idx].end) {
            if (idx == 1) {
                arg0->anim = 4;
                arg0->animFrame = ((AnimRange *)arg0->animTable)[4].start;
            } else {
                arg0->state = 4;
                arg0->anim = temp_s1;
                arg0->animFrame = ((AnimRange *)arg0->animTable)[3].start;
                arg0->unk8F = 0;
            }
        }
        break;
    case 4:
        if (ZakoAI_Type28_CheckHide_8013F4A8(arg0) == 0) {
            if (arg0->animFrame == ((AnimRange *)arg0->animTable)[arg0->anim].start + 0x14) {
                ZakoAI_Type28_Attack_8013F36C(arg0);
            }
            if (arg0->unk8F >= 3) {
                arg0->state = 6;
                arg0->anim = 0;
                arg0->animFrame = ((AnimRange *)arg0->animTable)[0].start;
                ZakoAI_Type28_SpawnFx_8013F220(arg0);
            }
        }
        break;
    case 6:
        Zako_DisableCollision_80051E54(arg0);
        if (arg0->animFrame >= ((AnimRange *)arg0->animTable)[arg0->anim].end) {
            arg0->state = 1;
            arg0->anim = 1;
            arg0->animFrame = ((AnimRange *)arg0->animTable)[1].start;
            ZakoAI_Type28_SpawnFx_8013F220(arg0);
            Obj_Countdown_800558AC(arg0, 0x3C);
        }
        break;
    }
    ZakoAI_Type28_HitReaction_8013F24C(arg0);
}
