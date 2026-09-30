#include "ctx.h"
#include "zako.h"

extern Zako D_800E6A20_zako[];

extern void ZakoAI_Type4F_Init_8013EA8C(Zako *);
extern void func_80058154(Zako *, s16);
extern void ZakoAI_Type4F_CheckHitMount_8013EA38(Zako *);
extern void ZakoAI_Type4F_Explode_8013E994(Zako *);
extern void ZakoAI_Type4F_SpawnTrailEffect_8013E7D8(Zako *);
extern void ZakoAI_Type4F_KnockBack_8013EB8C(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 ZakoAI_Type4F_KillIfThrowerGone_8013EBE8(Zako *, Zako *);
extern void ZakoAI_Type4F_PlaceAtThrower_8013E934(Zako *, Zako *);
extern void ZakoAI_Type4F_Bounce_8013E82C(Zako *);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

void ZakoAI_Type4F_Update_8013EC54(Zako *arg0) {
    Zako *ptr;
    s16 ang;
    s32 rem;
    u8 cnt;

    ptr = &D_800E6A20_zako[arg0->parent];
    if (!((arg0->flags.w >> 3) & 1)) {
        ZakoAI_Type4F_Init_8013EA8C(arg0);
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    if (arg0->kbMode != 0) {
        ZakoAI_Type4F_CheckHitMount_8013EA38(arg0);
        arg0->hitFlash = 0;
        return;
    }
    if ((arg0->flags.w >> 20) & 1) {
        arg0->flags.w &= 0xFFEFFFFF;
        ZakoAI_Type4F_Explode_8013E994(arg0);
    }
    ZakoAI_Type4F_SpawnTrailEffect_8013E7D8(arg0);
    ZakoAI_Type4F_KnockBack_8013EB8C(arg0);
    switch (arg0->state) {
    case 2:
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            ZakoAI_Type4F_Explode_8013E994(arg0);
        }
        break;
    case 1:
        if (ZakoAI_Type4F_KillIfThrowerGone_8013EBE8(arg0, ptr) == 0) {
            if (arg0->countdown != 0) {
                ZakoAI_Type4F_PlaceAtThrower_8013E934(arg0, ptr);
                cnt = arg0->countdown - 1;
                arg0->countdown = cnt;
                if (cnt == 0x1B) {
                    arg0->size = 0xA;
                }
                if (arg0->countdown == 0) {
                    ang = ptr->heading;
                    rem = (ang + 0x14A) % 0x1000;
                    arg0->velX = (s16)((u32)(func_8002FC40(rem) * 5) >> 9);
                    arg0->velZ = (s16)((u32)(func_8002FB70(rem) * 5) >> 9);
                    arg0->velY = -0x38;
                }
            } else {
                ZakoAI_Type4F_Bounce_8013E82C(arg0);
            }
        }
        break;
    }
}
