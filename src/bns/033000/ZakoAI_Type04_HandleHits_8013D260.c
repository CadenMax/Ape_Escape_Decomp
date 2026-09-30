#include "ctx.h"
#include "zako.h"

typedef struct SubD {
    u8 pad0[0x14];
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
    u16 unk1C;
} SubD;

extern s32 D_80141154_type04SmashPending;

extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s16 Zako_IsNearPathPoint_8005848C(Zako *, u16 *, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type04_SmashEffect_8013D040(Zako *);
extern void ZakoAI_Type04_AddHitSphereRaised_8013D208(Zako *, s32);
extern void ZakoAI_Type04_AddHitSphere_8013D1B8(Zako *);
extern void func_800A3820(void *, s32, s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void Sound_PlaySE_800878D0(s32);

void ZakoAI_Type04_HandleHits_8013D260(Zako *arg0) {
    SVECTOR sp10;
    SVECTOR sp18;
    s32 temp;

    temp = Zako_PopHitResult_8005830C(arg0, 0);
    switch (temp) {
    case 0xA:
        arg0->velZ = 0;
        arg0->velY = 0;
        arg0->velX = 0;
        if (arg0->life != 0) {
            arg0->life--;
            if (arg0->life == 0) {
                Obj_PlaySE_80055424(arg0, 0x4E);
            }
        }
        arg0->state = 5;
        arg0->anim = 6;
        arg0->animFrame = ((SubD *)arg0->animTable)->unk18;
        ZakoAI_Type04_SmashEffect_8013D040(arg0);
        D_80141154_type04SmashPending = 1;
        break;
    case 6:
        if (Zako_IsNearPathPoint_8005848C(arg0, (u16 *)&arg0->posX, 0x2BC, arg0->pathIdx) != 0) {
            arg0->state = 5;
            arg0->anim = 5;
            arg0->animFrame = ((SubD *)arg0->animTable)->unk14;
            D_80141154_type04SmashPending = 1;
            ZakoAI_Type04_SmashEffect_8013D040(arg0);
        } else if (arg0->state == 3) {
            arg0->state = 8;
            arg0->anim = 7;
            arg0->animFrame = ((SubD *)arg0->animTable)->unk1C;
            ZakoAI_Type04_AddHitSphereRaised_8013D208(arg0, 0x78);
            func_800A3820(&sp18, 0, 8);
            sp18.vx = arg0->posX + (s16) arg0->dir.vx / 6;
            sp18.vy = arg0->posY - 0x100;
            sp18.vz = arg0->posZ + (s16) arg0->dir.vz / 6;
            sp10 = sp18;
            Effect_Spawn_80069918(0x114, &sp10);
            Sound_PlaySE_800878D0(0x5F);
        }
        break;
    default:
        if (arg0->state == 3) {
            ZakoAI_Type04_AddHitSphereRaised_8013D208(arg0, 0x78);
        } else {
            ZakoAI_Type04_AddHitSphere_8013D1B8(arg0);
        }
        break;
    }
}
