#include "ctx.h"

typedef struct Deb {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x2C];
    s16 animFrame;                      // 0x5C object header animFrame
    u8 pad5E[2];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    u8 pad68[8];
    s16 vx;                             // x velocity
    s16 vy;                             // y velocity
    s16 vz;                             // z velocity
    s16 spinX;                          // added to rx each frame (mod 4096)
    s16 spinY;                          // added to ry each frame
    s16 spinZ;                          // added to rz each frame
    s16 rx;                             // rotation x
    s16 ry;                             // rotation y
    s16 rz;                             // rotation z
    s16 flag;                           // 1 = live part, 0 = done
} Deb;

typedef struct Obj {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
} Obj;

extern Deb D_80144688_type6BParts[7];
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;

extern s32 Zako_SetTypeModel_80052058(Deb *, s32);
extern void Zako_GetAnimTable_800520C8(Deb *, s32);

#define RAND0() (t = D_800AE9D0_rand1 * 5 + 1, D_800AE9D0_rand1 = t, t >> 8)
#define RAND1() (t = D_800AE9D2_rand2 * 5 + 1, D_800AE9D2_rand2 = t, t >> 8)
void ZakoAI_Type6B_ScatterParts_8013E9E0(Obj *obj) {
    Deb *p;
    s32 a;
    s32 i;
    u16 t;

    for (i = 0; i < 7; i++) {
        p = &D_80144688_type6BParts[i];
        Zako_SetTypeModel_80052058(p, i + 0x96);
        Zako_GetAnimTable_800520C8(p, i + 0x96);
        p->unk64 = 0x1000;
        p->animFrame = 0;
        p->unk62 = 0;
        p->unk60 = 0;
        p->unk66 = 3;
        p->x = obj->x + RAND1() - 0x80;
        p->y = obj->y - RAND1();
        p->z = obj->z + RAND1() - 0x80;
        a = RAND0() - 0x80;
        p->vx = a / 4;
        p->vz = (RAND0() - 0x80) / 4;
        p->vy = -RAND0() / 4 - 0x40;
        p->spinX = ((u16)(RAND0() % 6U) << 12) / 360;
        p->spinY = ((u16)(RAND0() % 6U) << 12) / 360;
        p->spinZ = ((u16)(RAND0() % 6U) << 12) / 360;
        p->rz = 0;
        p->ry = 0;
        p->rx = 0;
        p->flag = 1;
    }
}
