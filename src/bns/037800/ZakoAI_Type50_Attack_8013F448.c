#include "ctx.h"
#include "zako.h"

extern s32 D_80143164_type4EAttackSide;

extern void Zako_AddHitSphereNear_80058240(Zako *, s16, s16, s16, s16, s32, s32);
extern void ZakoAI_Type50_Slam_8013EEB8(Zako *);
extern void ZakoAI_Type50_DropChip_8013F1F8(Zako *, Zako *);

void ZakoAI_Type50_Attack_8013F448(Zako *arg0, Zako *arg1, s32 arg2, s32 arg3) {
    s32 temp;
    SVECTOR sp20;

    temp = arg1->animFrame - arg1->animTable[arg1->anim * 2];
    if (D_80143164_type4EAttackSide == arg0->unk8F) {
        if (temp >= arg2 && arg3 >= temp) {
            sp20.vx = (u16)arg0->posX;
            sp20.vy = (u16)arg0->posY - 0x12C;
            sp20.vz = (u16)arg0->posZ;
            Zako_AddHitSphereNear_80058240(arg0, (u16)arg0->radius + 0x64, sp20.vx, sp20.vy, sp20.vz, 1, 0x203);
        }
        if (arg1->state == 8) {
            if (temp == 0x1B || temp == 0x2A || temp == 0x3B || temp == 0x4A) {
                ZakoAI_Type50_Slam_8013EEB8(arg0);
            }
        }
        ZakoAI_Type50_DropChip_8013F1F8(arg0, arg1);
    }
}
