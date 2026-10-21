#include "ctx.h"
#include "zako.h"

extern s32 D_80143898_childrenCleared;
extern void ZakoAI_Type71_Init_8013FE88(Zako *);
extern void ZakoAI_Type71_ResetCamFlag_8013D0A0(void);
extern void ZakoAI_Type71_SetCamFlag_8013D0AC(void);
extern void ZakoAI_Type71_ClearCamFlag_8013D0BC(void);
extern void ZakoAI_Type71_Wreck_8013FCB4(Zako *);
extern void ZakoAI_Type71_UpdateBody_8013FDD0(Zako *);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 ZakoAI_Type71_CheckSpikeHit_8013FD00(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Camera_Shake_80048A20(s32);
extern void Mechanism_Signal_8005B8A0(s32, s32, s32);

// Life 0x18. When Spike comes within 0x800 (x/z) it rises to homeY - 2000 (y grows down: 2000 above home) and waits there until its four type-0x70 children have all been knocked away (D_80143898_childrenCleared); then it drops to home and is open to hits for 150 frames before it rises again. The hit that takes its last life breaks it into 16 pieces (models 0xA3/0xA4) and makes it model 0x82 (Wreck); in state 6 it calls Mechanism_Signal(13, 0, 0) every frame.
void ZakoAI_Type71_Update_8013FFA8(Zako *a) {
    if (!((a->flags.w >> 3) & 1)) {
        ZakoAI_Type71_Init_8013FE88(a);
        ZakoAI_Type71_ResetCamFlag_8013D0A0();
        a->flags.w |= 8;
    }

    if (a->monkeySignal == 4) {
        a->life = 0;
        ZakoAI_Type71_Wreck_8013FCB4(a);
        a->posY = -0xA00;
        a->monkeySignal = 0;
    } else {
        switch (a->state) {
        case 1:
            if (Player_WithinXZ_80057114(a->posX, a->posZ, 0x800)) {
                ZakoAI_Type71_SetCamFlag_8013D0AC();
                a->state = 5;
            }
            break;
        case 2:
            if (D_80143898_childrenCleared) {
                a->state = 3;
                a->size = 12;
            }
            break;
        case 3:
            a->velY += 3;
            a->posY += a->velY;
            if (a->posY > a->homeY) {
                a->posY = a->homeY;
                a->velY = 0;
                a->state = 4;
                Obj_Countdown_800558AC(a, 150);
                Obj_PlaySE_80055424(a, 0xB7);
                ZakoAI_Type71_SetCamFlag_8013D0AC();
                Camera_Shake_80048A20(1);
            }
            break;
        case 4:
            if (!ZakoAI_Type71_CheckSpikeHit_8013FD00(a) && !Obj_Countdown_800558AC(a, -1)) {
                a->state = 5;
            }
            break;
        case 5: {
            s32 bottom;
            a->velY -= 2;
            a->posY += a->velY;
            bottom = a->homeY - 2000;
            if (a->posY < bottom) {
                a->state = 2;
                a->posY = bottom;
                D_80143898_childrenCleared = 0;
                a->size = 0;
                ZakoAI_Type71_ClearCamFlag_8013D0BC();
            }
            break;
        }
        case 6:
            if (a->posY > a->homeY - 2000) {
                a->velY -= 2;
                a->posY += a->velY;
            } else {
                a->posY = a->homeY - 2000;
            }

            Mechanism_Signal_8005B8A0(13, 0, 0);
            a->status = 1;
            break;
        }

        ZakoAI_Type71_UpdateBody_8013FDD0(a);
    }
}
