#include "ctx.h"
#include "zako.h"

typedef struct Unk8013D88 {
    u16 unk00;
    u16 unk02;
} Unk8013D88;

extern s32 D_800EC2C8_playerPosY;

extern void ZakoAI_Type5F_Init_8013D684(void);
extern void func_80058154(Zako *, s16);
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

// ZAKO types 0x5F/0x61/0x63: orbiting flier that homes in on Spike with loop SE 0x70AF and explodes after 0x46 frames or on contact; shot down it drops items.
void ZakoAI_Type5F_Update_8013D738(Zako *arg0) {
    if (((arg0->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type5F_Init_8013D684();
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    if (Player_WithinXZ_80057114(arg0->posX, arg0->posZ, 0x800) != 0) {
        arg0->size = 5;
    } else {
        arg0->size = 0;
    }

    switch (arg0->state) {
    case 1:
        ZakoAI_Type5F_CheckHit_8013D4D8(arg0);
        Zako_OrbitPoint_80056258(arg0, arg0->homeX, arg0->homeZ, arg0->areaRadius, 6);
        if (Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->posX, arg0->posY, arg0->posZ, 0x400) != 0) {
            return;
        }
        if ((((D_800EC2C8_playerPosY - arg0->posY) < 0) ? (arg0->posY - D_800EC2C8_playerPosY) : (D_800EC2C8_playerPosY - arg0->posY)) < 0x200) {
            arg0->state = 2;
            arg0->anim = 1;
            arg0->animFrame = ((Unk8013D88 *)arg0->animTable)[1].unk00;
            Obj_Countdown_800558AC(arg0, 0x46);
            ZakoAI_Type5F_StartLoopSE_8013D374(arg0);
            arg0->flags.w |= 0x2000;
        }
        break;
    case 2:
        Zako_ClampAnimFrame_800570F4(arg0, ((Unk8013D88 *)arg0->animTable)[arg0->anim].unk02);
        if (arg0->countdown != 0) {
            arg0->countdown = arg0->countdown - 1;
        } else {
            ZakoAI_Type5F_Explode_8013D43C(arg0);
        }
        ZakoAI_Type5F_Chase_8013D538(arg0);
        ZakoAI_Type5F_Trail_8013D62C(arg0);
        ZakoAI_Type5F_CheckHit_8013D4D8(arg0);
        break;
    }
}
