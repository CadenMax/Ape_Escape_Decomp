#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Entry;

extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void ZakoAI_Type11_UpdateHitSpheres_8013D520(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern void ZakoAI_Type11_ChaseNearHome_8013D790(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s16 ZakoAI_Type11_SticksShaken_8013D000(void);
extern s16 ZakoAI_Type11_SticksShakenHard_8013D040(void);
extern void ZakoAI_Type11_StartDeath_8013D608(Zako *);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern s16 rcos(s16);
extern s16 rsin(s16);
extern void ZakoAI_Type11_SpawnDeathGlow_8013D660(Zako *, s32);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Shadow_Draw_8001F624(void *, s16, s16, s32);

// ZAKO type 0x11 (D_800AF430_zakoHandlers[0x11]): grabs Spike on touch; shaking the sticks (Pad travel >= 0x191, then >= 0x641) breaks free and kills it (state 7 shrinks it on a 0xC countdown); state 9 then waits through one immediate step and four 0x3C countdowns before it regrows at home (state 10, countdown 0x19).
void ZakoAI_Type11_Update_8013D914(Zako *z) {
    if (((z->flags.w >> 3) & 1) == 0) {
        z->radius = 0x8C;
        z->shadowSize = 0xC8;
        z->height = 0x78;
        z->collFlags = -0x4000;
        z->size = 0x19;
        z->weight = 10;
        z->hitAnim = 7;
        z->drops = 1;
        z->flags.w &= ~0x800;
        z->anim = 0;
        z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    ZakoAI_Type11_UpdateHitSpheres_8013D520(z);

    switch (z->state) {
    case 1:
        Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].end);
        ZakoAI_Type11_ChaseNearHome_8013D790(z);
        break;
    case 2:
        if (z->animFrame == ((Entry *)z->animTable)[z->anim].start + 7) {
            Obj_PlaySE_80055424(z, 0x69);
        }

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 3;
            z->anim = 3;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            Obj_Countdown_800558AC(z, 0x3C);
        }
        break;
    case 3:
        if (ZakoAI_Type11_SticksShaken_8013D000() != 0) {
            z->state = 4;
            Obj_PlaySE_80055424(z, 0x99);
        }

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 6;
            z->anim = 3;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            Obj_Countdown_800558AC(z, 2);
        }
        break;
    case 4:
        if ((z->animFrame - ((Entry *)z->animTable)[z->anim].start) % 10 == 0) {
            Obj_PlaySE_80055424(z, 0x99);
        }

        if (ZakoAI_Type11_SticksShakenHard_8013D040() != 0) {
            z->state = 5;
            z->anim = 2;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
            z->flags.w |= 0x800;
        } else if (ZakoAI_Type11_SticksShaken_8013D000() == 0) {
            z->state = 3;
        }
        break;
    case 6:
        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 5;
            z->anim = 2;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }
        break;
    case 5:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            if ((z->flags.w >> 11) & 1) {
                ZakoAI_Type11_StartDeath_8013D608(z);
                z->flags.w &= ~0x800;
            } else {
                Zako_EnableCollision_80051DEC(z);
                z->state = 8;
                z->anim = 0;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                Obj_Countdown_800558AC(z, 0x1E);
            }
        }
        break;
    case 8:
        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 1;
        }
        break;
    case 7:
        z->heading = (z->heading + 0xB6) % 0x1000;
        z->dir.vx = rcos(z->heading);
        z->dir.vz = rsin(z->heading);

        if (z->countdown != 0) {
            z->countdown--;
            z->size = z->countdown * 2;

            if (z->countdown < 13) {
                z->shadowSize -= 10;
            }

            ZakoAI_Type11_SpawnDeathGlow_8013D660(z, z->countdown >= 6);
        } else {
            z->size = 0;
            z->state = 9;
            z->unk8F = 0;
        }
        break;
    case 9:
        if (z->shadowSize != 0) {
            z->shadowSize -= 10;
            Shadow_Draw_8001F624(&z->posX, Zako_GetGroundY_80056C78(z, 0, 0, 0), z->shadowSize, z->groundTilt);
        }

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            if (++z->unk8F == 5) {
                z->state = 10;
                Obj_Countdown_800558AC(z, 0x19);
                z->posX = z->homeX;
                z->posY = z->homeY;
                z->posZ = z->homeZ;
            } else {
                Obj_Countdown_800558AC(z, 0x3C);
            }
        }
        break;
    case 10:
        z->size = 0x19 - z->countdown;
        z->shadowSize = (0x19 - z->countdown) * 8;

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            Zako_EnableCollision_80051DEC(z);
            z->height = 0;
            z->size = 0x19;
            z->state = 1;
        }
        break;
    }
}
