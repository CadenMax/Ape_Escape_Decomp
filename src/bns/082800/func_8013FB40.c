#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Shot {
    s16 x;
    s16 y;
    s16 z;
    s16 vx;
    s16 vy;
    s16 vz;
    s16 timer;
    s16 owner;
    s16 gravity;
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

extern Shot D_80144640[];
extern Actor D_800E6A20_zako[];
extern ShotTarget D_801447E0;

extern void func_8013FAC0(Shot *);
extern void func_8013FB00(Shot *);
extern s32 func_8013FA7C(Shot *);
extern void func_8013F550(s32);
extern s32 func_8005830C(Actor *, s32);
extern void Sound_PlaySEAt_80087AF8(s32, Vec3s *);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern s32 func_8005815C(Actor *, s32, s16, s16, s16, s32, s32);

void func_8013FB40(void) {
    Vec3s pos;
    Vec3s tmp;
    Shot *p;
    Actor *owner;
    s32 i;
    s32 res;
    ShotTarget *g = &D_801447E0;

    for (i = 3; i >= 0; i--) {
        p = &D_80144640[i];
        if (p->timer != 0) {
            p->timer++;
            p->vy += p->gravity;
            owner = &D_800E6A20_zako[p->owner];
            func_8013FAC0(p);
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            res = func_8005830C(owner, 0);
            if (func_8013FA7C(p) != 0 || owner->unk28 + 0x600 < p->y || res == 6) {
                tmp.x = p->x;
                tmp.y = p->y;
                tmp.z = p->z;
                pos = tmp;
                Sound_PlaySEAt_80087AF8(0x4D, &pos);
                p->timer = 0;
                func_8013FB00(p);
            } else {
                g->unk24 = p->x;
                g->unk28 = p->y;
                g->unk2C = p->z;
                g->unk60.vx = p->vx;
                g->unk60.vy = p->vy;
                g->unk60.vz = p->vz;
                func_80030200(&g->unk60, &g->unk60);
                func_8013F550(3);
                owner->unkB4 = func_8005815C(owner, 0x64, p->x, p->y, p->z, 0x201, 0x203);
            }
        }
    }
}
