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
    u8 padB8[0x13];
    s8 unkCB;
} Actor;

typedef struct ShotTarget {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x30];
    SVECTOR unk60;
} ShotTarget;

extern Shot D_801421D0[];
extern ShotTarget D_80142270;

extern void func_8013E2E0(Shot *);
extern void func_8013E320(Shot *);
extern s32 func_8013E2A4(Shot *);
extern void func_8013E018(s32, s32);
extern s32 func_8005830C(Actor *, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern s32 func_8005815C(Actor *, s32, s16, s16, s16, s32, s32);

void func_8013E360(Actor *self) {
    Shot *p;
    s32 i;
    s32 res;

    for (i = 7; i >= 0; i--) {
        p = &D_801421D0[i];
        if (p->timer != 0 && p->owner == self->unkCB) {
            p->timer++;
            p->vy += 4;
            func_8013E2E0(p);
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            res = func_8005830C(self, 0);
            if (func_8013E2A4(p) != 0 || self->unk28 + 0x600 < p->y || res == 6) {
                p->timer = 0;
                func_8013E320(p);
                Obj_PlaySE_80055424(self, 0x4D);
            } else {
                D_80142270.unk24 = p->x;
                D_80142270.unk28 = p->y;
                D_80142270.unk2C = p->z;
                D_80142270.unk60.vx = p->vx;
                D_80142270.unk60.vy = p->vy;
                D_80142270.unk60.vz = p->vz;
                func_80030200(&D_80142270.unk60, &D_80142270.unk60);
                func_8013E018(0, 3);
                self->unkB4 = func_8005815C(self, 0x1E, p->x, p->y, p->z, 1, 0x203);
            }
        }
    }
}
