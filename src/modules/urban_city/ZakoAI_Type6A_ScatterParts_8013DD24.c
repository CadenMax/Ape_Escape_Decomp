#include "ctx.h"
#include "zako.h"

typedef struct Deb {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x2C];
    s16 animFrame;                      // 0x5C Zako.animFrame offset, 0 at scatter
    u8 pad5E[2];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    u8 pad68[8];
    s16 vx;                             // 0x70 same field as UpdateParts Obj.vx
    s16 vy;                             // 0x72 same field as UpdateParts Obj.vy
    s16 vz;                             // 0x74 same field as UpdateParts Obj.vz
    s16 rvx;                            // 0x76 same field as UpdateParts Obj.rvx
    s16 rvy;                            // 0x78 same field as UpdateParts Obj.rvy
    s16 rvz;                            // 0x7A same field as UpdateParts Obj.rvz
    s16 rx;                             // 0x7C same field as UpdateParts Obj.rx
    s16 ry;                             // 0x7E same field as UpdateParts Obj.ry
    s16 rz;                             // 0x80 same field as UpdateParts Obj.rz
    s16 active;                         // 0x82 same field as UpdateParts Obj.active
} Deb;

extern Deb D_80141908_type6AParts[7];
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern s32 Zako_SetTypeModel_80052058(Deb *, s32);
extern void Zako_GetAnimTable_800520C8(Deb *, s32);

#define RAND0() (t = D_800AE9D0_rand1 * 5 + 1, D_800AE9D0_rand1 = t, t >> 8)
#define RAND1() (t = D_800AE9D2_rand2 * 5 + 1, D_800AE9D2_rand2 = t, t >> 8)
void ZakoAI_Type6A_ScatterParts_8013DD24(Zako *obj) {
    Deb *p;
    s32 i;
    u16 t;

    for (i = 0; i < 7; i++) {
        p = &D_80141908_type6AParts[i];
        Zako_SetTypeModel_80052058(p, i + 0x8F);
        Zako_GetAnimTable_800520C8(p, i + 0x8F);
        p->unk64 = 0x1000;
        p->animFrame = 0;
        p->unk62 = 0;
        p->unk60 = 0;
        p->unk66 = 3;
        p->x = obj->posX + RAND1() - 0x80;
        p->y = obj->posY - RAND1();
        p->z = obj->posZ + RAND1() - 0x80;
        p->vx = (RAND0() - 0x80) / 4;
        p->vz = (RAND0() - 0x80) / 4;
        p->vy = -RAND0() / 4 - 0x40;
        p->rvx = ((u16)(RAND0() % 6U) << 12) / 360;
        p->rvy = ((u16)(RAND0() % 6U) << 12) / 360;
        p->rvz = ((u16)(RAND0() % 6U) << 12) / 360;
        p->rz = 0;
        p->ry = 0;
        p->rx = 0;
        p->active = 1;
    }
}
