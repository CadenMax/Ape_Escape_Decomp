#include "ctx.h"
#include "zako.h"

extern Zako D_800E6A20_zako[];

extern void ZakoAI_Type50_Init_8013F608(Zako *);
extern void func_80058154(Zako *, s32);
extern void ZakoAI_Type50_FollowParent_8013F56C(Zako *, Zako *);
extern void ZakoAI_Type50_Attack_8013F448(Zako *, Zako *, s32, s32);
extern void ZakoAI_Type50_CheckHit_8013F020(Zako *);
extern void ZakoAI_Type50_Die_8013EFDC(Zako *);
extern void Zako_EnableCollision_80051DEC(Zako *);

// ZAKO type 0x50: one of the two parts of type 0x4E (side unk8F), riding the parent's attach point and acting on the parent's state.
void ZakoAI_Type50_Update_8013F71C(Zako *arg0) {
    Zako *p;

    p = &D_800E6A20_zako[arg0->parent];
    if (!((arg0->flags.w >> 3) & 1)) {
        ZakoAI_Type50_Init_8013F608(arg0);
        arg0->flags.w |= 8;
    }
    func_80058154(arg0, arg0->radius);
    ZakoAI_Type50_FollowParent_8013F56C(arg0, p);
    switch (p->state) {
    case 2:
        arg0->size = 10;
        break;
    case 7:
        ZakoAI_Type50_Attack_8013F448(arg0, p, 0x1B, 0x23);
        ZakoAI_Type50_CheckHit_8013F020(arg0);
        break;
    case 8:
        ZakoAI_Type50_Attack_8013F448(arg0, p, 0x18, 0x50);
        ZakoAI_Type50_CheckHit_8013F020(arg0);
        break;
    case 4:
        Zako_EnableCollision_80051DEC(arg0);
        ZakoAI_Type50_CheckHit_8013F020(arg0);
        break;
    case 5:
        ZakoAI_Type50_CheckHit_8013F020(arg0);
        break;
    case 6:
        ZakoAI_Type50_Die_8013EFDC(arg0);
        break;
    }
}
