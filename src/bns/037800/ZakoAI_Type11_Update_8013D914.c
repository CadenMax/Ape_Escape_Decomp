#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

extern void func_80058154(Zako *, s16);
extern void ZakoAI_Type11_UpdateHitSpheres_8013D520(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern void ZakoAI_Type11_ChaseNearHome_8013D790(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s16 ZakoAI_Type11_SticksShaken_8013D000(void);
extern s16 ZakoAI_Type11_SticksShakenHard_8013D040(void);
extern void ZakoAI_Type11_StartDeath_8013D608(Zako *);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);
extern void ZakoAI_Type11_SpawnDeathDust_8013D660(Zako *, s32);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Shadow_Draw_8001F624(void *, s16, s16, s32);

// ZAKO type 0x11 (D_800AF430_zakoHandlers[0x11]): grabs Spike on touch; shaking the sticks (Pad travel >= 0x191, then >= 0x641) breaks free and kills it, and it regrows at home after 5 x 60 frames.
void ZakoAI_Type11_Update_8013D914(Zako *arg0) {
    if (((arg0->flags.w >> 3) & 1) == 0) {
        arg0->radius = 0x8C;
        arg0->shadowSize = 0xC8;
        arg0->viewRadius = 0x78;
        arg0->collFlags = -0x4000;
        arg0->size = 0x19;
        arg0->weight = 10;
        arg0->hitAnim = 7;
        arg0->drops = 1;
        arg0->flags.w &= ~0x800;
        arg0->anim = 0;
        arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    ZakoAI_Type11_UpdateHitSpheres_8013D520(arg0);
    switch (arg0->state) {
    case 1:
        Zako_ClampAnimFrame_800570F4(arg0, ((Entry *)arg0->animTable)[arg0->anim].unk2);
        ZakoAI_Type11_ChaseNearHome_8013D790(arg0);
        break;
    case 2:
        if (arg0->animFrame == ((Entry *)arg0->animTable)[arg0->anim].unk0 + 7) {
            Obj_PlaySE_80055424(arg0, 0x69);
        }
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            arg0->state = 3;
            arg0->anim = 3;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            Obj_Countdown_800558AC(arg0, 0x3C);
        }
        break;
    case 3:
        if (ZakoAI_Type11_SticksShaken_8013D000() != 0) {
            arg0->state = 4;
            Obj_PlaySE_80055424(arg0, 0x99);
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 6;
            arg0->anim = 3;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            Obj_Countdown_800558AC(arg0, 2);
        }
        break;
    case 4:
        if ((arg0->animFrame - ((Entry *)arg0->animTable)[arg0->anim].unk0) % 10 == 0) {
            Obj_PlaySE_80055424(arg0, 0x99);
        }
        if (ZakoAI_Type11_SticksShakenHard_8013D040() != 0) {
            arg0->state = 5;
            arg0->anim = 2;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
            arg0->flags.w |= 0x800;
        } else if (ZakoAI_Type11_SticksShaken_8013D000() == 0) {
            arg0->state = 3;
        }
        break;
    case 6:
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 5;
            arg0->anim = 2;
            arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
        }
        break;
    case 5:
        if (arg0->animFrame >= ((Entry *)arg0->animTable)[arg0->anim].unk2) {
            if ((arg0->flags.w >> 11) & 1) {
                ZakoAI_Type11_StartDeath_8013D608(arg0);
                arg0->flags.w &= ~0x800;
            } else {
                Zako_EnableCollision_80051DEC(arg0);
                arg0->state = 8;
                arg0->anim = 0;
                arg0->animFrame = ((Entry *)arg0->animTable)[arg0->anim].unk0;
                Obj_Countdown_800558AC(arg0, 0x1E);
            }
        }
        break;
    case 8:
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->state = 1;
        }
        break;
    case 7:
        arg0->heading = (arg0->heading + 0xB6) % 0x1000;
        arg0->dir.vx = func_8002FC40(arg0->heading);
        arg0->dir.vz = func_8002FB70(arg0->heading);
        if (arg0->countdown != 0) {
            arg0->countdown--;
            arg0->size = arg0->countdown * 2;
            if (arg0->countdown < 13) {
                arg0->shadowSize -= 10;
            }
            ZakoAI_Type11_SpawnDeathDust_8013D660(arg0, arg0->countdown >= 6);
        } else {
            arg0->size = 0;
            arg0->state = 9;
            arg0->unk8F = 0;
        }
        break;
    case 9:
        if (arg0->shadowSize != 0) {
            arg0->shadowSize -= 10;
            Shadow_Draw_8001F624(&arg0->posX, Zako_GetGroundY_80056C78(arg0, 0, 0, 0), arg0->shadowSize, arg0->groundTilt);
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            if (++arg0->unk8F == 5) {
                arg0->state = 10;
                Obj_Countdown_800558AC(arg0, 0x19);
                arg0->posX = arg0->homeX;
                arg0->posY = arg0->homeY;
                arg0->posZ = arg0->homeZ;
            } else {
                Obj_Countdown_800558AC(arg0, 0x3C);
            }
        }
        break;
    case 10:
        arg0->size = 0x19 - arg0->countdown;
        arg0->shadowSize = (0x19 - arg0->countdown) * 8;
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            Zako_EnableCollision_80051DEC(arg0);
            arg0->viewRadius = 0;
            arg0->size = 0x19;
            arg0->state = 1;
        }
        break;
    }
}
