#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Vec3u {
    u16 x;
    u16 y;
    u16 z;
    u16 w;
} Vec3u;

extern Player D_800EC2A0_player;

extern s32 ZakoAI_Type42_CheckValidHit_8014018C(void);
extern void *func_800A3820(void *, s32, s32);
extern void Effect_Spawn_80069918(s32, Vec3u *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);
extern void Zako_LoadModel_80052058(Zako *, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);

s32 ZakoAI_Type42_TakeHit_80140298(Zako *arg0) {
    Vec3u sp18;
    Vec3u sp20;
    s32 temp;
    s32 temp2;

    if ((arg0->state != 5) && (arg0->state != 2) && (ZakoAI_Type42_CheckValidHit_8014018C() != 0)) {
        func_800A3820(&sp20, 0, 8);
        sp20.x = arg0->posX;
        sp20.y = arg0->posY;
        sp20.z = arg0->posZ;
        sp18 = sp20;
        Effect_Spawn_80069918(5, &sp18);
        Effect_Spawn_80069918(0x108, &sp18);
        temp = arg0->life;
        arg0->status = 0;
        if (temp != 0) {
            temp2 = temp - 1;
            arg0->life = temp2;
            if (((temp2 & 0xFF) != 0) && ((arg0->flags.w & 1) != 0)) {
                arg0->state = 5;
                arg0->anim = 4;
                arg0->animFrame = arg0->animTable[8];
                Obj_PlaySE_80055424(arg0, 0x78);
            } else {
                arg0->life = 0;
                Zako_SpawnEffect_80057524(arg0, 0x102, 0, 0x12C, 0);
                Obj_PlaySE_80055424(arg0, 0x79);
                arg0->status = 2;
                arg0->velY = -0x5A;
                arg0->state = 6;
                arg0->rotZ = 0;
                arg0->rotX = 0;
                arg0->flags.w &= ~1;
                arg0->anim = 1;
                arg0->flags.w = (arg0->flags.w & 0xFF3FFFFF) | 0x400000;
                arg0->animFrame = arg0->animTable[2];
                Zako_LoadModel_80052058(arg0, 0x8D);
            }
            Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.posX - arg0->posX, D_800EC2A0_player.posZ - arg0->posZ, 0, 0x1000);
            return 1;
        }
        Obj_PlaySE_80055424(arg0, 0x60);
        return 1;
    }
    return 0;
}
