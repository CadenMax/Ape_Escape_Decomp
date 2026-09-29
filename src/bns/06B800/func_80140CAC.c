#include "ctx.h"

typedef struct Shot {
    s16 x;
    s16 y;
    s16 z;
    s16 vx;
    s16 vy;
    s16 vz;
    s16 timer;
    s16 owner;
    u8 pad10[4];
} Shot;

typedef struct Actor {
    u8 pad0[0x28];
    s32 unk28;
    u8 pad2C[0x88];
    s32 unkB4;
    u8 padB8[0x2C];
} Actor;

typedef struct ShotTarget {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x30];
    SVECTOR unk60;
} ShotTarget;

extern Shot D_801440F0[];
extern Actor D_800E6A20_zako[];
extern ShotTarget D_80144190;

extern void func_80140C0C(Shot *);
extern void func_80140C4C(Shot *);
extern s32 func_80140BC8(Shot *);
extern void func_80140938(s32, s32);
extern s32 func_8005830C(Actor *, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern s32 func_8005815C(Actor *, s32, s16, s16, s16, s32, s32);

void func_80140CAC(void) {
    Shot *p;
    Actor *owner;
    s32 i;
    ShotTarget *g = &D_80144190;

    for (i = 7; i >= 0; i--) {
        p = &D_801440F0[i];
        if (p->timer != 0) {
            p->timer++;
            p->vy += 4;
            owner = &D_800E6A20_zako[p->owner];
            func_80140C0C(p);
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            if (func_8005830C(owner, 0) == 6) {
                p->timer = 0;
                func_80140C4C(p);
                Obj_PlaySE_80055424(owner, 0x6B);
                continue;
            }
            if (func_80140BC8(p) != 0 || owner->unk28 + 0x600 < p->y) {
                p->timer = 0;
                func_80140C4C(p);
                continue;
            }
            g->unk24 = p->x;
            g->unk28 = p->y;
            g->unk2C = p->z;
            g->unk60.vx = p->vx;
            g->unk60.vy = p->vy;
            g->unk60.vz = p->vz;
            func_80030200(&g->unk60, &g->unk60);
            func_80140938(0, 3);
            owner->unkB4 = func_8005815C(owner, 0x1E, p->x, p->y, p->z, 1, 0x203);
        }
    }
}
