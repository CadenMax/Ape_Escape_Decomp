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

extern Shot D_801412E0[];
extern ShotTarget D_80141380;

extern void func_8013F654(Shot *);
extern void func_8013F694(Shot *);
extern s32 func_8013F618(Shot *);
extern void func_8013F38C(s32, s32);
extern s32 func_8005830C(Actor *, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern s32 func_8005815C(Actor *, s32, s16, s16, s16, s32, s32);

void func_8013F6D4(Actor *self) {
    Shot *p;
    s32 i;
    s32 res;

    for (i = 7; i >= 0; i--) {
        p = &D_801412E0[i];
        if (p->timer != 0 && p->owner == self->unkCB) {
            p->timer++;
            p->vy += 4;
            func_8013F654(p);
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            res = func_8005830C(self, 0);
            if (func_8013F618(p) != 0 || self->unk28 + 0x600 < p->y || res == 6) {
                p->timer = 0;
                func_8013F694(p);
                Obj_PlaySE_80055424(self, 0x4D);
            } else {
                D_80141380.unk24 = p->x;
                D_80141380.unk28 = p->y;
                D_80141380.unk2C = p->z;
                D_80141380.unk60.vx = p->vx;
                D_80141380.unk60.vy = p->vy;
                D_80141380.unk60.vz = p->vz;
                func_80030200(&D_80141380.unk60, &D_80141380.unk60);
                func_8013F38C(0, 3);
                self->unkB4 = func_8005815C(self, 0x1E, p->x, p->y, p->z, 1, 0x203);
            }
        }
    }
}
