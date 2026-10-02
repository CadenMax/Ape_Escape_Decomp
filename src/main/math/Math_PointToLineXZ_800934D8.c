#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

typedef struct P2 {
    s16 x;
    s16 y;
} P2;

typedef struct Trig {
    u8 pad0[8];
    s16 x;                              // sphere centre
    s16 y;                              // sphere centre
    s16 z;                              // sphere centre
    s16 radius;                         // sphere radius: nothing happens while Spike is farther than this from (x, y, z); also the hit shape's radius
    s16 unk10;                          // probably the hurt kind: 1 -> hit word 0x301 (Player_StartHurtEffect kind 1, SE 0x34), 2 -> 0x401 (kind 3, SE 0x35), else 0x201 (kind 2, SE 0x33); damage is 1 in every case
} Trig;

typedef struct Eff {
    s32 x;                              // CollisionShape.x (include/collision.h:16)
    s32 y;                              // CollisionShape.y (include/collision.h:17)
    s32 z;                              // CollisionShape.z (include/collision.h:18)
    u8 padC[0xC];
    SVECTOR unk18;
    s16 radius;                         // CollisionShape.radius (include/collision.h:23)
    u8 pad22[2];
    s16 unk24;
    s16 flags;                          // CollisionShape.flags (include/collision.h:30)
} Eff;

typedef struct Obj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Obj;

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;

extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern s32 Vec_Length_80046638(s32, s32, s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern Eff *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, s32);
extern s32 Gimmick_PushDirInBox_80093928(s32, RoomObj *, SVECTOR *);
extern void Player_SetPush_80066F4C(SVECTOR *, s32);

s32 Math_PointToLineXZ_800934D8(P2 *a, P2 *b, s16 ang, s32 *out) {
    s32 cc;
    s32 ss;
    s32 cs;
    s32 r;

    cc = func_8002FB70(ang) * func_8002FB70(ang) / 4096;
    ss = func_8002FC40(ang) * func_8002FC40(ang) / 4096;
    cs = func_8002FC40(ang) * func_8002FB70(ang) / 4096;
    out[1] = cs * (a->x - b->x) / 4096 + ss * b->y / 4096 + cc * a->y / 4096;
    out[0] = cs * (a->y - b->y) / 4096 + cc * b->x / 4096 + ss * a->x / 4096;
    r = Vec_Length_80046638(out[0] - a->x, out[1] - a->y, 0);
    out[2] = Vec_Length_80046638(out[0] - b->x, out[1] - b->y, 0);
    return r;
}

// // Gimmick update: while Spike is within `radius` of the entry's point (x, y, z), registers a type-6 attack shape there (flags 0x202, hit word 0x201/0x301/0x401 by unk10); Player_HandleContact turns it into 1 damage and a knockback away from the centre. The sphere twin of Gimmick_HazardBox_80091E04
s32 HazardSphere_Update_800936D0(Trig *t) {
    Player *c;
    SVECTOR v;
    Eff *e;
    s16 k;
    s32 d;

    c = &D_800EC2A0_player;
    d = Vec_Length_80046638(c->posX - t->x, c->posY - t->y, c->posZ - t->z);
    if (t->radius < d) {
        return 0;
    }
    v.vx = c->posX - t->x;
    v.vy = c->posY - t->y;
    v.vz = c->posZ - t->z;
    func_80030200(&v, &v);
    switch (t->unk10) {
    case 1:
        k = 0x301;
        break;
    case 2:
        k = 0x401;
        break;
    default:
        k = 0x201;
        break;
    }
    e = Collision_AllocShape_80072280();
    if (e != 0) {
        e->unk18 = v;
        e->x = t->x;
        e->y = t->y;
        e->z = t->z;
        e->radius = t->radius;
        e->unk24 = k;
        e->flags = 0x202;
        Collision_Set_80071EA4(6, e, 0);
    }
    return 0;
}

