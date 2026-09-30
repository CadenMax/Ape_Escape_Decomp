#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 unk_0;
    u16 unk_2;
} AnimRange;

extern void ZakoAI_Type28_InitStats_80141038(void);
extern void ZakoAI_Type28_InitShots_80140A00(Zako *);
extern void func_80058154(Zako *, s16);
extern s32 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Shadow_Draw_8001F624(s32 *, s16, s16, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s16, s32, s16, s32);
extern void ZakoAI_Type28_StartEmerge_80140F44(Zako *);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern s32 ZakoAI_Type28_CheckAttacked_80141110(Zako *);
extern void ZakoAI_Type28_Fire_80140FD4(Zako *);
extern void ZakoAI_Type28_SpawnEffect_80140E88(Zako *);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void ZakoAI_Type28_CheckSpikeHit_80140EB4(Zako *);

void ZakoAI_Type28_Update_8014116C(Zako *arg0) {
    u8 temp_a0;
    s32 temp_s1;

    if (!((arg0->flags.w >> 3) & 1)) {
        ZakoAI_Type28_InitStats_80141038();
        arg0->shadowSize = 0x64;
        arg0->size = 0;
        arg0->countdown = 0;
        arg0->flags.w = arg0->flags.w & ~1;
        ZakoAI_Type28_InitShots_80140A00(arg0);
        arg0->flags.w = arg0->flags.w | 8;
    }
    func_80058154(arg0, arg0->radius);
    temp_s1 = arg0->state;
    switch (temp_s1) {
    case 1:
        arg0->size = 0;
        Shadow_Draw_8001F624(&arg0->posX, (s16) Zako_GetGroundY_80056C78(arg0, 0, 0, 0), arg0->shadowSize, arg0->groundTilt);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            if (Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->homeX, arg0->posY, arg0->homeZ, 0x5DC) == 0) {
                ZakoAI_Type28_StartEmerge_80140F44(arg0);
                arg0->size = 0xE;
                Zako_EnableCollision_80051DEC(arg0);
            }
        }
        break;
    case 3:
        Zako_TurnToPlayer_8005698C(arg0);
        temp_a0 = arg0->anim;
        if (arg0->animFrame >= ((AnimRange *)arg0->animTable)[temp_a0].unk_2) {
            if (temp_a0 == 1) {
                arg0->anim = 4;
                arg0->animFrame = ((AnimRange *)arg0->animTable)[4].unk_0;
            } else {
                arg0->state = 4;
                arg0->anim = temp_s1;
                arg0->animFrame = ((AnimRange *)arg0->animTable)[3].unk_0;
                arg0->unk8F = 0;
            }
        }
        break;
    case 4:
        if (ZakoAI_Type28_CheckAttacked_80141110(arg0) == 0) {
            if (arg0->animFrame == ((AnimRange *)arg0->animTable)[arg0->anim].unk_0 + 0x14) {
                ZakoAI_Type28_Fire_80140FD4(arg0);
            }
            if (arg0->unk8F >= 3) {
                arg0->state = 6;
                arg0->anim = 0;
                arg0->animFrame = ((AnimRange *)arg0->animTable)[0].unk_0;
                ZakoAI_Type28_SpawnEffect_80140E88(arg0);
            }
        }
        break;
    case 6:
        Zako_DisableCollision_80051E54(arg0);
        if (arg0->animFrame >= ((AnimRange *)arg0->animTable)[arg0->anim].unk_2) {
            arg0->state = 1;
            arg0->anim = 1;
            arg0->animFrame = ((AnimRange *)arg0->animTable)[1].unk_0;
            ZakoAI_Type28_SpawnEffect_80140E88(arg0);
            Obj_Countdown_800558AC(arg0, 0x3C);
        }
        break;
    }
    ZakoAI_Type28_CheckSpikeHit_80140EB4(arg0);
}
