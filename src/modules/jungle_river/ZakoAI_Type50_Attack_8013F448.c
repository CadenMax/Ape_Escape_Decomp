#include "ctx.h"
#include "zako.h"

extern s32 D_80143164_type4EAttackSide;

extern void Zako_AddHitSphereNear_80058240(Zako *, s16, s16, s16, s16, s32, s32);
extern void ZakoAI_Type50_Slam_8013EEB8(Zako *);
extern void ZakoAI_Type50_DropLeaf_8013F1F8(Zako *, Zako *);

void ZakoAI_Type50_Attack_8013F448(Zako *z, Zako *body, s32 from, s32 to) {
    s32 frame;
    SVECTOR pos;

    frame = body->animFrame - body->animTable[body->anim * 2];

    if (D_80143164_type4EAttackSide == z->unk8F) {
        if (frame >= from && to >= frame) {
            pos.vx = (u16)z->posX;
            pos.vy = (u16)z->posY - 0x12C;
            pos.vz = (u16)z->posZ;
            Zako_AddHitSphereNear_80058240(z, (u16)z->radius + 0x64, pos.vx, pos.vy, pos.vz, 1, 0x203);
        }

        if (body->state == 8) {
            if (frame == 0x1B || frame == 0x2A || frame == 0x3B || frame == 0x4A) {
                ZakoAI_Type50_Slam_8013EEB8(z);
            }
        }

        ZakoAI_Type50_DropLeaf_8013F1F8(z, body);
    }
}
