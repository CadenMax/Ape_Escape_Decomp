#include "ctx.h"

typedef struct Deb {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x2C];
    s16 animFrame;                      // 0x5C animation frame (Zako.animFrame offset)
    u8 pad5E[2];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    u8 pad68[8];
    s16 velX;                           // 0x70 velocity; UpdateDebris adds 7 to velY per frame
    s16 velY;                           // 0x72
    s16 velZ;                           // 0x74
    s16 spinX;                          // 0x76 added to rotX..Z per frame (mod 0x1000)
    s16 spinY;                          // 0x78
    s16 spinZ;                          // 0x7A
    s16 rotX;                           // 0x7C rotation angles (RotMatrixYXZ)
    s16 rotY;                           // 0x7E
    s16 rotZ;                           // 0x80
    u8 owner;                           // 0x82 slot of the zako that burst
    u8 life;                            // 0x83 frames left (0x3C); 0 = not drawn
} Deb;

typedef struct Obj {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0xCB - 0x30];
    u8 slot;                            // 0xCB Zako.slot
} Obj;

typedef struct Vec { s32 x, y, z; } Vec;
extern Vec D_80143780_bodyBoxes;
extern void Zako_AddFrameHook_800575A8(void *);
extern void ZakoAI_Type71_UpdateDebris_8013FAB8();

extern Deb D_801438B0_type71Debris[16];
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern s32 Zako_SetTypeModel_80052058(Deb *, s32);
extern void Zako_GetAnimTable_800520C8(Deb *, s32);

#define RAND0() (t = D_800AE9D0_rand1 * 5 + 1, D_800AE9D0_rand1 = t, t >> 8)
#define RAND1() (t = D_800AE9D2_rand2 * 5 + 1, D_800AE9D2_rand2 = t, t >> 8)
void ZakoAI_Type71_ScatterDebris_8013F78C(Obj *obj) {
    Deb *p;
    s32 i;
    u16 t;
    Vec *v = &D_80143780_bodyBoxes;

    for (i = 0; i < 16; i++) {
        p = &D_801438B0_type71Debris[i];
        Zako_SetTypeModel_80052058(p, (i & 1) + 0xA3);
        Zako_GetAnimTable_800520C8(p, (i & 1) + 0xA3);
        p->unk64 = 0x1000;
        p->animFrame = 0;
        p->unk62 = 0;
        p->unk60 = 0;
        p->unk66 = 3;
        p->x = v->x + RAND1() - 0x80;
        p->y = v->y - RAND1();
        p->z = v->z + RAND1() - 0x80;
        p->velX = (RAND0() - 0x80) / 6;
        p->velZ = (RAND0() - 0x80) / 6;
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

    Zako_AddFrameHook_800575A8(ZakoAI_Type71_UpdateDebris_8013FAB8);
}
