#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Sub88 {
    u8 pad0[4]; // 0x00
    u16 anim1Start;                     // animTable[1].start
    u8 pad6[0x10 - 0x6]; // 0x06
    u16 anim4Start;                     // animTable[4].start
} Sub88;

extern Player D_800EC2A0_player;

extern void memset(void *, s32, s32);
extern s32 ZakoAI_Type42_CheckValidHit_8013E864(void);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void Obj_TurnToward_8005687C(Zako *, s32, s32, s32, s32);

s32 ZakoAI_Type42_TakeHit_8013E970(Zako *e) {
    SVECTOR pos;
    SVECTOR v;

    // CheckValidHit takes the zako; e reaches it through a0
    if (e->state != 5 && e->state != 2 && ZakoAI_Type42_CheckValidHit_8013E864() != 0) {
        memset(&v, 0, 8);
        v.vx = e->posX;
        v.vy = e->posY;
        v.vz = e->posZ;
        pos = v;
        Effect_Spawn_80069918(5, &pos);
        Effect_Spawn_80069918(0x108, &pos);

        e->status = 0;

        if (e->life != 0) {
            e->life--;
            if (e->life != 0 && (e->flags.w & 1)) {
                e->state = 5;
                e->anim = 4;
                e->animFrame = ((Sub88 *)e->animTable)->anim4Start;
                Obj_PlaySE_80055424(e, 0x78);
            } else {
                e->life = 0;
                Zako_SpawnEffect_80057524(e, 0x102, 0, 0x12C, 0);
                Obj_PlaySE_80055424(e, 0x79);
                e->status = 2;
                e->velY = -0x5A;
                e->state = 6;
                e->rotZ = 0;
                e->rotX = 0;
                e->flags.w &= ~1;
                e->anim = 1;
                e->flags.w = (e->flags.w & 0xFF3FFFFF) | 0x400000;
                e->animFrame = ((Sub88 *)e->animTable)->anim1Start;
                Zako_SetTypeModel_80052058(e, 0x8D);
            }

            Obj_TurnToward_8005687C(e, (s16)(D_800EC2A0_player.posX - e->posX), (s16)(D_800EC2A0_player.posZ - e->posZ), 0, 0x1000);
            return 1;
        }

        Obj_PlaySE_80055424(e, 0x60);
        return 1;
    }

    return 0;
}
