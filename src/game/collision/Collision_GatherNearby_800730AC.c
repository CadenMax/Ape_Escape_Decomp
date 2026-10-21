#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 x, y, z;
    s16 sizeX, sizeY, sizeZ;            // 0x0A box[2]
} Obj;

typedef struct {
    s16 x, y, z;
    s16 sizeX, sizeY, sizeZ;            // 0x0A the node's half-depth
    Obj *node;                          // 0x0C the floor node found under the probe, 0 = none
} Ent;

typedef struct {
    s32 vx, vy, vz, pad;
    s32 moveY;                          // CollisionShape.moveY
} Pos;

extern Ent *D_800B2190_collisionProbes;
extern u8 *D_800B21A0_collisionSkip;
extern Game D_800EC410_game;
extern Obj *Ground_FindNode_8004F708(Ent *);
extern void Collision_OffsetProbes_8007343C(s32, s32);
extern s32 Collision_BoxOutOfRange_80073B00(RoomObj *, Pos *);

s32 Collision_GatherNearby_800730AC(s16 ownerType, Pos *pos) {
    Ent *e;
    s16 i;
    s32 x;
    s16 y;
    s32 z;
    s32 quad;
    s32 t;
    Obj *node;
    Ent *p;

    D_800B2190_collisionProbes[0].x = pos->vx;
    y = pos->vy;
    D_800B2190_collisionProbes[0].y = y;

    if (pos->moveY > 0) {
        D_800B2190_collisionProbes[0].y = y + pos->moveY;
    }

    D_800B2190_collisionProbes[0].z = pos->vz;

    for (i = 1; i < 8; i++) {
        D_800B2190_collisionProbes[i].x = D_800B2190_collisionProbes[0].x;
        D_800B2190_collisionProbes[i].y = D_800B2190_collisionProbes[0].y;

        if (i >= 4) {
            D_800B2190_collisionProbes[i].y -= 0x200;
        }

        D_800B2190_collisionProbes[i].z = D_800B2190_collisionProbes[0].z;
    }

    quad = ((((pos->vx + D_800EC410_game.gridHalfX) % 512 - 256) >> 31) & 2) | (((pos->vz + D_800EC410_game.gridHalfZ) % 512 - 256) < 0);
    switch (quad) {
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
        node = Ground_FindNode_8004F708(&D_800B2190_collisionProbes[i]);
        D_800B2190_collisionProbes[i].node = node;
        if (node != 0) {
            D_800B2190_collisionProbes[i].sizeX = node->sizeX;
            D_800B2190_collisionProbes[i].sizeY = node->sizeY;
            D_800B2190_collisionProbes[i].sizeZ = node->sizeZ;
            t = node->x;
            D_800B2190_collisionProbes[i].x = (t << 9) - D_800EC410_game.gridHalfX + 0x100;
            t = node->y;
            D_800B2190_collisionProbes[i].y = -(t << 9);
            t = node->z;
            D_800B2190_collisionProbes[i].z = (t << 9) - D_800EC410_game.gridHalfZ + 0x100;
        }
    }

    for (i = D_800EC410_game.roomObjCount - 1; i >= 0; i--) {
        D_800B21A0_collisionSkip[i] = 0;

        if (D_800EC410_game.roomObjs[i].flags & 0x8000) {
            D_800B21A0_collisionSkip[i] = 1;
        } else if (D_800EC410_game.roomObjs[i].kind != 14) {
            if (ownerType == 1 && D_800EC410_game.roomObjs[i].kind == 1) {
                D_800EC410_game.roomObjs[i].unk32 = -1;
            }

            if (Collision_BoxOutOfRange_80073B00(&D_800EC410_game.roomObjs[i], pos)) {
                D_800B21A0_collisionSkip[i] = 1;
            }
        }
    }

    return 0;
}
