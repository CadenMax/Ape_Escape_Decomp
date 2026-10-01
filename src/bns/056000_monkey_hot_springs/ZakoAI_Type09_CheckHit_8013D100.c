#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

extern s32 Math_AngleXZ_80046360(s32 x, s32 y);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void ZakoAI_Type09_HitFX_8013D000(Zako *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Sound_PlaySE_800878D0(s32);

s32 ZakoAI_Type09_CheckHit_8013D100(Zako *o) {
    if ((o->contact >> 28) != 0xB) {
        return 0;
    }
    o->state = 6;
    o->anim = 6;
    o->animFrame = o->animTable[0xC];
    o->velY = -0x78;
    o->flags.w &= ~0x10000;
    o->unkA8 = 0xF0;
    o->orbitAngle = Math_AngleXZ_80046360(o->posX - D_800EC2A0_player.posX, o->posZ - D_800EC2A0_player.posZ) % 0x1000;
    o->heading = (o->orbitAngle + 0x800) % 0x1000;
    o->dir.vx = func_8002FC40(o->heading);
    o->dir.vz = func_8002FB70(o->heading);
    o->turnLeft = 0;
    ZakoAI_Type09_HitFX_8013D000(o, 0, -200, 0);
    Obj_PlaySE_80055424(o, 0xB4);
    Sound_PlaySE_800878D0(0x5F);
    Sound_PlaySE_800878D0(0x15);
    return 1;
}
