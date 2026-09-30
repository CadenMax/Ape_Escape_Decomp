#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 x, y, z;
    s16 unk6, unk8, unkA;
} Obj;

typedef struct {
    s16 x, y, z;
    s16 unk6, unk8, unkA;
    Obj *unkC;
} Ent;

typedef struct {
    s32 vx, vy, vz, pad;
    s32 unk10;
} Pos;

extern Ent *D_800B2190_collisionProbes;
extern u8 *D_800B21A0;
extern Game D_800EC410_game;
extern Obj *Ground_FindNode_8004F708(Ent *);
extern void Collision_OffsetProbes_8007343C(s32, s32);
extern s32 Collision_BoxOutOfRange_80073B00(RoomObj *, Pos *);

s32 Collision_GatherNearby_800730AC(s16 arg0, Pos *arg1) {
    Ent *e;
    s16 i;
    s32 x;
    s16 y;
    s32 z;
    s32 k;
    s32 t;
    Obj *o;
    Ent *p;

    D_800B2190_collisionProbes[0].x = arg1->vx;
    y = arg1->vy;
    D_800B2190_collisionProbes[0].y = y;
    if (arg1->unk10 > 0) {
        D_800B2190_collisionProbes[0].y = y + arg1->unk10;
    }
    D_800B2190_collisionProbes[0].z = arg1->vz;
    for (i = 1; i < 8; i++) {
        D_800B2190_collisionProbes[i].x = D_800B2190_collisionProbes[0].x;
        D_800B2190_collisionProbes[i].y = D_800B2190_collisionProbes[0].y;
        if (i >= 4) {
            D_800B2190_collisionProbes[i].y -= 0x200;
        }
        D_800B2190_collisionProbes[i].z = D_800B2190_collisionProbes[0].z;
    }
    k = ((((arg1->vx + D_800EC410_game.gridHalfX) % 512 - 256) >> 31) & 2) | (((arg1->vz + D_800EC410_game.gridHalfZ) % 512 - 256) < 0);
    switch (k) {
    case 0:
        Collision_OffsetProbes_8007343C(0x200, 0x200);
        break;
    case 1:
        Collision_OffsetProbes_8007343C(0x200, -0x200);
        break;
    case 2:
        Collision_OffsetProbes_8007343C(-0x200, 0x200);
        break;
    case 3:
        Collision_OffsetProbes_8007343C(-0x200, -0x200);
        break;
    }
    for (i = 7; i >= 0; i--) {
        o = Ground_FindNode_8004F708(&D_800B2190_collisionProbes[i]);
        D_800B2190_collisionProbes[i].unkC = o;
        if (o != 0) {
            D_800B2190_collisionProbes[i].unk6 = o->unk6;
            D_800B2190_collisionProbes[i].unk8 = o->unk8;
            D_800B2190_collisionProbes[i].unkA = o->unkA;
            t = o->x;
            D_800B2190_collisionProbes[i].x = (t << 9) - D_800EC410_game.gridHalfX + 0x100;
            t = o->y;
            D_800B2190_collisionProbes[i].y = -(t << 9);
            t = o->z;
            D_800B2190_collisionProbes[i].z = (t << 9) - D_800EC410_game.gridHalfZ + 0x100;
        }
    }
    for (i = D_800EC410_game.roomObjCount - 1; i >= 0; i--) {
        D_800B21A0[i] = 0;
        if (D_800EC410_game.roomObjs[i].flags & 0x8000) {
            D_800B21A0[i] = 1;
        } else if (D_800EC410_game.roomObjs[i].kind != 14) {
            if (arg0 == 1 && D_800EC410_game.roomObjs[i].kind == 1) {
                D_800EC410_game.roomObjs[i].unk32 = -1;
            }
            if (Collision_BoxOutOfRange_80073B00(&D_800EC410_game.roomObjs[i], arg1)) {
                D_800B21A0[i] = 1;
            }
        }
    }
    return 0;
}
