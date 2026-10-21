#include "ctx.h"

typedef struct {
    s8 x, y;
} Pos;

typedef struct {
    u8 state;
    u8 cur;
    u8 dst;
    u8 pad3[3];
    union {
        struct {
            s8 tx, ty;
            s8 x, y;
            s8 dx, dy;
        } b;

        struct {
            s16 t;
            s16 v;
            s16 d;
        } h;
    } u;

    u8 dur;
    u8 padD;
} Ent;

typedef struct {
    u8 pad0[0x210];
    Ent ent[4];
} Obj;

extern Pos D_80115E40_armPoses[];
extern s16 D_80115E54_armAngles[];
extern s16 Banana_DancerArmRotStep_801045F0(Obj *, s32, s32);

void Banana_DancerArmStart_80104410(Obj *o, s32 i, u8 dst, u8 mode, u8 dur) {
    switch (mode) {
    case 0:
    case 1:
        o->ent[i].state = 1;
        o->ent[i].dur = dur;
        o->ent[i].dst = dst;
        o->ent[i].u.b.x = D_80115E40_armPoses[o->ent[i].cur].x;
        o->ent[i].u.b.y = D_80115E40_armPoses[o->ent[i].cur].y;
        o->ent[i].u.b.tx = D_80115E40_armPoses[dst].x;
        o->ent[i].u.b.ty = D_80115E40_armPoses[dst].y;
        o->ent[i].u.b.dx = (D_80115E40_armPoses[dst].x - o->ent[i].u.b.x) / dur;
        o->ent[i].u.b.dy = (D_80115E40_armPoses[dst].y - o->ent[i].u.b.y) / dur;
        break;
    case 2:
    case 3:
        if (dst == 0) {
            o->ent[i].state = 0;
            break;
        }

        o->ent[i].state = 2;
        o->ent[i].dur = dur;
        o->ent[i].dst = dst;
        o->ent[i].u.h.v = D_80115E54_armAngles[o->ent[i].cur];
        o->ent[i].u.h.t = D_80115E54_armAngles[dst];

        if (mode == 2) {
            o->ent[i].u.h.d = Banana_DancerArmRotStep_801045F0(o, i, 0x200);
        } else {
            o->ent[i].u.h.d = Banana_DancerArmRotStep_801045F0(o, i, -0x200);
        }
        break;
    }
}
