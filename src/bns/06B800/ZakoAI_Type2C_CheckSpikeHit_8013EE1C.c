#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct SubB4 {
    s32 x;
    s32 y;
    s32 z;
    u8 pad0C[0x2C - 0x0C];
    u32 unk2C;
} SubB4;

extern Player D_800EC2A0_player;
extern s32 D_8014389C_childrenAway;
extern s32 D_80143898_childrenCleared;

extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern s32 Collision_GetShape_800721D0(s32);
extern s32 Zako_TakeDamage_800525C0(Zako *, s32);
extern void Effect_Hit_8006B42C(SVECTOR *);
extern void Obj_PlaySE_80055424(Zako *, s32);

s32 ZakoAI_Type2C_CheckSpikeHit_8013EE1C(Zako *arg0) {
    SVECTOR sp18;
    SubB4 *temp_s1;

    temp_s1 = (SubB4 *)arg0->hit[0];
    if (arg0->hitFlash != 0) {
        return 0;
    }
    if ((temp_s1->unk2C >> 0x1C) != 0xB) {
        return 0;
    }
    Obj_TurnToward_8005687C(arg0, (s16) (D_800EC2A0_player.posX - arg0->posX), (s16) (D_800EC2A0_player.posZ - arg0->posZ), 0, 0x1000);
    if (Zako_TakeDamage_800525C0(arg0, Collision_GetShape_800721D0((u16) temp_s1->unk2C & 0xFFF)) != 0) {
        if (arg0->type == 0x2C) {
            arg0->state = 8;
        } else {
            arg0->state = 4;
            arg0->anim = 2;
            arg0->animFrame = arg0->animTable[4];
            arg0->life = 4;
            arg0->velY = -0xA0;
            D_8014389C_childrenAway += 1;
            if (D_8014389C_childrenAway == 4) {
                D_80143898_childrenCleared = 1;
            }
        }
    } else {
        arg0->state = 3;
        arg0->anim = 3;
        arg0->animFrame = arg0->animTable[6];
    }
    sp18.vx = temp_s1->x;
    sp18.vy = temp_s1->y;
    sp18.vz = temp_s1->z;
    Effect_Hit_8006B42C(&sp18);
    Obj_PlaySE_80055424(arg0, 0x15);
    Obj_PlaySE_80055424(arg0, 0xB8);
    arg0->hitFlash = 0x14;
}
