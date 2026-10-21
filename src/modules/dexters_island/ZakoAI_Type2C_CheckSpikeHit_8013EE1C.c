#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct SubB4 {
    s32 x;
    s32 y;
    s32 z;
    u8 pad0C[0x2C - 0x0C];
    u32 contact;                        // 0x2C CollisionShape.contact
} SubB4;

extern Player D_800EC2A0_player;
extern s32 D_8014389C_childrenAway;
extern s32 D_80143898_childrenCleared;

extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern s32 Collision_GetShape_800721D0(s32);
extern s32 Zako_TakeDamage_800525C0(Zako *, s32);
extern void Effect_Hit_8006B42C(SVECTOR *);
extern void Obj_PlaySE_80055424(Zako *, s32);

s32 ZakoAI_Type2C_CheckSpikeHit_8013EE1C(Zako *z) {
    SVECTOR pos;
    SubB4 *box;

    box = (SubB4 *)z->hit[0];

    if (z->hitFlash != 0) {
        return 0;
    }

    if ((box->contact >> 0x1C) != 0xB) {
        return 0;
    }

    Obj_TurnToward_8005687C(z, (s16) (D_800EC2A0_player.posX - z->posX), (s16) (D_800EC2A0_player.posZ - z->posZ), 0, 0x1000);

    if (Zako_TakeDamage_800525C0(z, Collision_GetShape_800721D0((u16) box->contact & 0xFFF)) != 0) {
        if (z->type == 0x2C) {
            z->state = 8;
        } else {
            z->state = 4;
            z->anim = 2;
            z->animFrame = z->animTable[4];
            z->life = 4;
            z->velY = -0xA0;
            D_8014389C_childrenAway += 1;
            if (D_8014389C_childrenAway == 4) {
                D_80143898_childrenCleared = 1;
            }
        }
    } else {
        z->state = 3;
        z->anim = 3;
        z->animFrame = z->animTable[6];
    }

    pos.vx = box->x;
    pos.vy = box->y;
    pos.vz = box->z;
    Effect_Hit_8006B42C(&pos);
    Obj_PlaySE_80055424(z, 0x15);
    Obj_PlaySE_80055424(z, 0xB8);
    z->hitFlash = 0x14;
    // falls off the end with no return value; Update tests the result
}
