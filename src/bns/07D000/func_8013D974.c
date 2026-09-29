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
    s16 grav;
    u8 pad12[2];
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

extern Shot D_80141DF0[];
extern Actor D_800E6A20_zako[];
extern ShotTarget D_80141F90;

extern void func_8013D810(Shot *);
extern void func_8013D890(Shot *, s32);
extern s32 func_8013D7CC(Shot *);
extern void func_8013D208(s32);
extern s32 func_8005830C(Actor *, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern s32 func_8005815C(Actor *, s32, s16, s16, s16, s32, s32);

void func_8013D974(void) {
    Shot *p;
    Actor *owner;
    s32 i;
    ShotTarget *g = &D_80141F90;

    for (i = 3; i >= 0; i--) {
        p = &D_80141DF0[i];
        if (p->timer != 0) {
            p->timer++;
            p->vy += p->grav;
            owner = &D_800E6A20_zako[p->owner];
            func_8013D810(p);
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            if (func_8005830C(owner, 0) == 6 || owner->unk28 + 0x600 < p->y) {
                func_8013D890(p, 0);
            }
            if (func_8013D7CC(p) != 0) {
                func_8013D890(p, 1);
                continue;
            }
            g->unk24 = p->x;
            g->unk28 = p->y;
            g->unk2C = p->z;
            g->unk60.vx = p->vx;
            g->unk60.vy = p->vy;
            g->unk60.vz = p->vz;
            func_80030200(&g->unk60, &g->unk60);
            func_8013D208(3);
            owner->unkB4 = func_8005815C(owner, 0x64, p->x, p->y, p->z, 0x201, 0x203);
        }
    }
}
