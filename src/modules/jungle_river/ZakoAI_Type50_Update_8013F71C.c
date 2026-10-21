#include "ctx.h"
#include "zako.h"

extern Zako D_800E6A20_zako[];

extern void ZakoAI_Type50_Init_8013F608(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern void ZakoAI_Type50_FollowParent_8013F56C(Zako *, Zako *);
extern void ZakoAI_Type50_Attack_8013F448(Zako *, Zako *, s32, s32);
extern void ZakoAI_Type50_CheckHit_8013F020(Zako *);
extern void ZakoAI_Type50_Die_8013EFDC(Zako *);
extern void Zako_EnableCollision_80051DEC(Zako *);

// ZAKO type 0x50: one of the two parts of type 0x4E (side unk8F), riding the parent's attach point and acting on the parent's state.
void ZakoAI_Type50_Update_8013F71C(Zako *z) {
    Zako *body;

    body = &D_800E6A20_zako[z->parent];

    if (!((z->flags.w >> 3) & 1)) {
        ZakoAI_Type50_Init_8013F608(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    ZakoAI_Type50_FollowParent_8013F56C(z, body);

    switch (body->state) {
    case 2:
        z->size = 10;
        break;
    case 7:
        ZakoAI_Type50_Attack_8013F448(z, body, 0x1B, 0x23);
        ZakoAI_Type50_CheckHit_8013F020(z);
        break;
    case 8:
        ZakoAI_Type50_Attack_8013F448(z, body, 0x18, 0x50);
        ZakoAI_Type50_CheckHit_8013F020(z);
        break;
    case 4:
        Zako_EnableCollision_80051DEC(z);
        ZakoAI_Type50_CheckHit_8013F020(z);
        break;
    case 5:
        ZakoAI_Type50_CheckHit_8013F020(z);
        break;
    case 6:
        ZakoAI_Type50_Die_8013EFDC(z);
        break;
    }
}
