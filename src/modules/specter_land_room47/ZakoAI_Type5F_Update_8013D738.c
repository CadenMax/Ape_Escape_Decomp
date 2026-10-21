#include "ctx.h"
#include "zako.h"

typedef struct Unk8013D88 {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Unk8013D88;

extern s32 D_800EC2C8_playerPosY;

extern void ZakoAI_Type5F_Init_8013D684(void);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void ZakoAI_Type5F_CheckHit_8013D4D8(Zako *);
extern void Zako_OrbitPoint_80056258(Zako *, s16, s16, s16, s32);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern void ZakoAI_Type5F_StartLoopSE_8013D374(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern void ZakoAI_Type5F_Explode_8013D43C(Zako *);
extern void ZakoAI_Type5F_Chase_8013D538(Zako *);
extern void ZakoAI_Type5F_Trail_8013D62C(Zako *);

// ZAKO types 0x5F/0x61/0x63: orbiting flier that homes in on Spike with loop SE 0x70AF when he is in range and within 0x200 in y, and explodes when its 0x46 countdown runs out (the 71st frame of the chase) or on contact; shot down it drops items.
void ZakoAI_Type5F_Update_8013D738(Zako *z) {
    if (((z->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type5F_Init_8013D684(); // takes z; it arrives through a0
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (Player_WithinXZ_80057114(z->posX, z->posZ, 0x800) != 0) {
        z->size = 5;
    } else {
        z->size = 0;
    }

    switch (z->state) {
    case 1:
        ZakoAI_Type5F_CheckHit_8013D4D8(z);
        Zako_OrbitPoint_80056258(z, z->homeX, z->homeZ, z->areaRadius, 6);

        if (Zako_IsPlayerOutOfRange_8005656C(z, z->posX, z->posY, z->posZ, 0x400) != 0) {
            return;
        }

        if ((((D_800EC2C8_playerPosY - z->posY) < 0) ? (z->posY - D_800EC2C8_playerPosY) : (D_800EC2C8_playerPosY - z->posY)) < 0x200) {
            z->state = 2;
            z->anim = 1;
            z->animFrame = ((Unk8013D88 *)z->animTable)[1].start;
            Obj_Countdown_800558AC(z, 0x46);
            ZakoAI_Type5F_StartLoopSE_8013D374(z);
            z->flags.w |= 0x2000;
        }
        break;
    case 2:
        Zako_ClampAnimFrame_800570F4(z, ((Unk8013D88 *)z->animTable)[z->anim].end);

        if (z->countdown != 0) {
            z->countdown = z->countdown - 1;
        } else {
            ZakoAI_Type5F_Explode_8013D43C(z);
        }

        ZakoAI_Type5F_Chase_8013D538(z);
        ZakoAI_Type5F_Trail_8013D62C(z);
        ZakoAI_Type5F_CheckHit_8013D4D8(z);
        break;
    }
}
