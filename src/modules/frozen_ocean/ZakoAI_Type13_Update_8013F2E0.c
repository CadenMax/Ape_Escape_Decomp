#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Entry;

extern Player D_800EC2A0_player;

extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void ZakoAI_Type13_EndKnockback_8013F26C(Zako *);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern void Zako_ReturnToHomeY_80055BBC(Zako *, s32);
extern void Zako_MoveAboveGround_80056400(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern void ZakoAI_Type13_StartAttack_8013EFF8(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void ZakoAI_Type13_StartCharge_8013F21C(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type13_Charge_8013F0F8(Zako *);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void ZakoAI_Type13_StartReturn_8013EF6C(Zako *);
extern void ZakoAI_Type13_ReturnHome_8013F030(Zako *);
extern void Zako_PlayCycleSE_80054240(Zako *);

void ZakoAI_Type13_Update_8013F2E0(Zako *z) {
    s16 y;

    if (((z->flags.w >> 3) & 1) == 0) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x5B;
        z->radius = 0x3C;
        z->attack = 0x201;
        z->collFlags = -0x7EFD;
        z->height = 0x64;
        z->hitAnim = 1;
        z->life = 6;
        z->drops = 8;
        y = z->homeY - 0xC8;
        z->homeY = y;
        z->posY = y;
        z->anim = 0;
        z->flags.w |= 0x200000;
        z->animFrame = ((Entry *)z->animTable)->start;
        Zako_InitOrbit_80055F3C(z, 8);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (z->kbMode != 0) {
        z->flags.w &= ~0xC00000;
        ZakoAI_Type13_EndKnockback_8013F26C(z);
        return;
    }

    switch (z->state) {
    case 1:
        Zako_OrbitHome_80055E8C(z, 8);
        Zako_ReturnToHomeY_80055BBC(z, 8);
        Zako_MoveAboveGround_80056400(z, 0x14);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            if (Zako_SeesPlayer_800567D8(z, 0x168, -0x1000, 0x400) != 0) {
                ZakoAI_Type13_StartAttack_8013EFF8(z);
            }
        }
        break;
    case 2:
        Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - (u16)z->posX, D_800EC2A0_player.posZ - (u16)z->posZ, 0, 0x1000);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end - 0xA) {
            ZakoAI_Type13_StartCharge_8013F21C(z);
        }
        break;
    case 3:
        if (z->unk8F < 3) {
            z->unk8F++;
            if (z->unk8F == 3) {
                Obj_PlaySE_80055424(z, 0xA6);
            }
        }

        ZakoAI_Type13_Charge_8013F0F8(z);

        if (Zako_GetGroundY_80056C78(z, 0, 0, 0) < z->posY) {
            ZakoAI_Type13_StartReturn_8013EF6C(z);
        } else if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            if (z->anim != 4) {
                z->anim = 4;
                z->animFrame = ((Entry *)z->animTable)[4].start;
            }
        }
        break;
    case 4:
        ZakoAI_Type13_ReturnHome_8013F030(z);
        break;
    case 5:
        Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - (u16)z->posX, D_800EC2A0_player.posZ - (u16)z->posZ, 0, 0x1000);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            if (++z->unk8F == 3) {
                if (Zako_SeesPlayer_800567D8(z, 0x168, -0x1000, 0x400) != 0) {
                    ZakoAI_Type13_StartAttack_8013EFF8(z);
                } else {
                    z->state = 1;
                    z->countdown = 0;
                }
            }
        }
        break;
    }

    Zako_PlayCycleSE_80054240(z);
}
