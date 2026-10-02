#include "ctx.h"
#include "zako.h"

typedef struct SubD {
    u8 pad0[0x14];
    u16 anim5Start;                     // animTable[5].start
    u16 unk16;
    u16 anim6Start;                     // animTable[6].start
    u16 unk1A;
    u16 anim7Start;                     // animTable[7].start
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

void ZakoAI_Type04_HandleHits_8013D260(Zako *z) {
    SVECTOR fxPos;
    SVECTOR pos;
    s32 hit;

    hit = Zako_PopHitResult_8005830C(z, 0);
    switch (hit) {
    // Hit result 0xA: stop, take a life (SE 0x4E at 0) and play the smash (anim 6, chunks,
    // Camera_Shake(2)). Probably the T-Rex hitting its head on the rocks: its letter (PAL .bin 0x2AB590 /
    // 0x2AB5E4) says to run to the rocks and that if he hits his head hard enough he might drop that
    // monkey. At life 0 ZakoAI_Type04_Update sets status 1, and MonkeyAct_InPlace_8003DC9C tests
    // Zako_GetStatusBySpawn == 1.
    case 0xA:
        z->velZ = 0;
        z->velY = 0;
        z->velX = 0;
        if (z->life != 0) {
            z->life--;
            if (z->life == 0) {
                Obj_PlaySE_80055424(z, 0x4E);
            }
        }
        z->state = 5;
        z->anim = 6;
        z->animFrame = ((SubD *)z->animTable)->anim6Start;
        ZakoAI_Type04_SmashEffect_8013D040(z);
        D_80141154_type04SmashPending = 1;
        break;
    case 6:
        if (Zako_IsNearPathPoint_8005848C(z, (u16 *)&z->posX, 0x2BC, z->pathIdx) != 0) {
            z->state = 5;
            z->anim = 5;
            z->animFrame = ((SubD *)z->animTable)->anim5Start;
            D_80141154_type04SmashPending = 1;
            ZakoAI_Type04_SmashEffect_8013D040(z);
        } else if (z->state == 3) {
            z->state = 8;
            z->anim = 7;
            z->animFrame = ((SubD *)z->animTable)->anim7Start;
            ZakoAI_Type04_AddHitSphereRaised_8013D208(z, 0x78);
            func_800A3820(&pos, 0, 8);
            pos.vx = z->posX + (s16) z->dir.vx / 6;
            pos.vy = z->posY - 0x100;
            pos.vz = z->posZ + (s16) z->dir.vz / 6;
            fxPos = pos;
            Effect_Spawn_80069918(0x114, &fxPos);
            Sound_PlaySE_800878D0(0x5F);
        }
        break;
    default:
        if (z->state == 3) {
            ZakoAI_Type04_AddHitSphereRaised_8013D208(z, 0x78);
        } else {
            ZakoAI_Type04_AddHitSphere_8013D1B8(z);
        }
        break;
    }
}
