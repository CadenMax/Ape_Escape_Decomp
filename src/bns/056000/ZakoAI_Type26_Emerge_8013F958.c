#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Sub {
    /* 0x00 */ char pad0[4];
    /* 0x04 */ u16 unk4;
} Sub;

extern Player D_800EC2A0_player;

extern void ZakoAI_Type26_BurrowFX_8013F89C(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s16, s32);

void ZakoAI_Type26_Emerge_8013F958(Zako *z) {
    z->state = 3;
    z->anim = 1;
    z->animFrame = ((Sub *)z->animTable)->unk4;
    z->velZ = 0;
    z->velY = 0;
    z->velX = 0;
    ZakoAI_Type26_BurrowFX_8013F89C(z);
    Obj_TurnToward_8005687C(z, (s16)(D_800EC2A0_player.posX - z->posX), (s16)(D_800EC2A0_player.posZ - z->posZ), 0, 0x1000);
}
