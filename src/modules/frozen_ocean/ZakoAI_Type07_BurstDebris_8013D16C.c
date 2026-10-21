#include "ctx.h"
#include "zakoshots.h"
#include "zako.h"

typedef struct Deb {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x2C];
    s16 animFrame;                      // animation frame posed by Model_PoseBones_800157A0 (BurstDebris sets 0)
    u8 pad5E[2];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    u8 pad68[8];
    s16 velX;                           // added to x each frame
    s16 velY;                           // added to y; +7 per frame, halved and negated on hitting the floor
    s16 velZ;                           // added to z each frame
    s16 spinX;                          // added to rotX each frame (mod 4096)
    s16 spinY;                          // added to rotY each frame
    s16 spinZ;                          // added to rotZ each frame
    s16 rotX;                           // rotation angles (&rotX is the SVECTOR for RotMatrixYXZ)
    s16 rotY;                           // rotY
    s16 rotZ;                           // rotZ
    u8 owner;                           // the bursting walker's zako slot (its homeY/posY are the floor)
    u8 life;                            // frames left: 0x3C at the burst, -1 per frame; 0 = inactive
} Deb;

extern ZakoType07Collider D_80140B80_type07BackCollider;
extern void Zako_AddFrameHook_800575A8(void *);
extern void ZakoAI_Type07_UpdateDebris_8013D488();

extern Deb D_80140BC8_type07Debris[16];
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern s32 Zako_SetTypeModel_80052058(Deb *, s32);
extern void Zako_GetAnimTable_800520C8(Deb *, s32);

#define RAND0() (t = D_800AE9D0_rand1 * 5 + 1, D_800AE9D0_rand1 = t, t >> 8)
#define RAND1() (t = D_800AE9D2_rand2 * 5 + 1, D_800AE9D2_rand2 = t, t >> 8)
void ZakoAI_Type07_BurstDebris_8013D16C(Zako *obj) {
    Deb *p;
    s32 i;
    u16 t;
    ZakoType07Collider *v;

    for (i = 0; i < 16; i++) {
        p = &D_80140BC8_type07Debris[i];
        Zako_SetTypeModel_80052058(p, (i & 1) + 0xA1);
        Zako_GetAnimTable_800520C8(p, (i & 1) + 0xA1);
        v = &D_80140B80_type07BackCollider;
        p->unk64 = 0x1000;
        p->animFrame = 0;
        p->unk62 = 0;
        p->unk60 = 0;
        p->unk66 = 3;
        p->x = v->x + RAND1() - 0x80;
        p->y = v->y - RAND1();
        p->z = v->z + RAND1() - 0x80;
        p->velX = (RAND0() - 0x80) / 4;
        p->velZ = (RAND0() - 0x80) / 4;
        p->velY = -RAND0() / 4 - 0x40;
        p->spinX = ((u16)(RAND0() % 20U) << 12) / 360;
        p->spinY = ((u16)(RAND0() % 20U) << 12) / 360;
        p->spinZ = ((u16)(RAND0() % 20U) << 12) / 360;
        p->rotZ = 0;
        p->rotY = 0;
        p->rotX = 0;
        p->life = 0x3C;
        p->owner = obj->slot;
    }

    Zako_AddFrameHook_800575A8(ZakoAI_Type07_UpdateDebris_8013D488);
}
