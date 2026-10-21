#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

typedef struct Pos {
    s32 x;
    s32 y;
    s32 z;
    u8 padC[0x34 - 0xC];
    s16 floorObj;                       // CollisionShape.floorObj
} Pos;

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern s32 *D_800B2194_collisionPos;
extern s32 Ground_ShapeHalfCylinder_8004FFE8(s16, s16 *, s32 *, s32 *);
extern s32 Ground_LyingTubeHeight_800500F8(s16, s16 *, s32 *, s32 *);
extern s32 Collision_DiagonalDistance_80077518(s32, s32 *, RoomObj *, s32 *);
extern s32 Ground_TestShape_8004F8A4(s32, RoomObj *, s32 *, s32 *);

s32 Collision_FindObjUnder_80079328(Pos *pos, s16 mode) {
    s32 *out = (s32 *)0x1F8000F0;
    s32 *d = (s32 *)0x1F8000FC;
    s32 *r = (s32 *)0x1F800108;
    Game *g;
    RoomObj *e;
    s16 i;
    u16 f;
    s32 k;

    if (mode == 1) {
        if ((D_800EC2A0_player.stateFlags & 0xF0) == 0xE0) {
            return 0;
        }

        if (D_800EC2A0_player.state == 0x23 || D_800EC2A0_player.state == 0x4A || D_800EC2A0_player.state == 0x2D) {
            return 0;
        }
    }

    if (D_800EC410_game.playerMode == 6 && mode == 1) {
        return 0;
    }

    g = &D_800EC410_game;
    for (i = g->roomObjCount - 1; i >= 0; i--) {
        e = &g->roomObjs[i];
        if ((e->flags & 0xF) == 3) {
            continue;
        }

        if (e->flags & 0x8000) {
            continue;
        }

        if (((u8)e->kind) == 9) {
            continue;
        }

        f = e->shape;
        if ((f & 0xF000) == 0x3000) {
            k = f & 0xFF;
            if ((u32)(k - 0x46) < 4) {
                continue;
            }

            if ((u32)(k - 0x24) < 2) {
                d[0] = pos->x - e->x;
                d[1] = pos->y - e->y;
                d[2] = pos->z - e->z;
                if (Ground_ShapeHalfCylinder_8004FFE8(k, &e->sizeX, d, r) == 0) {
                    continue;
                }

                if (pos->y < e->y - *r) {
                    continue;
                }

                if (e->y + *r < pos->y) {
                    continue;
                }

                pos->floorObj = i;
            } else if ((u32)(k - 0x53) < 2) {
                d[0] = pos->x - e->x;
                d[1] = pos->y - e->y;
                d[2] = pos->z - e->z;
                if (Ground_LyingTubeHeight_800500F8(k, &e->sizeX, d, r) == 0) {
                    continue;
                }

                if (pos->y < e->y - *r) {
                    continue;
                }

                if (e->y - *r + 0x40 < pos->y) {
                    continue;
                }

                pos->floorObj = i;
            } else {
                if ((e->x - pos->x) * (e->x - pos->x) + (e->z - pos->z) * (e->z - pos->z) >= e->sizeX * e->sizeX) {
                    continue;
                }

                if (pos->y < e->y - e->sizeY) {
                    continue;
                }

                if (e->y < pos->y) {
                    continue;
                }

                pos->floorObj = i;
            }
        } else if ((f & 0xF000) == 0x4000) {
            if (pos->x < e->x - e->sizeX || e->x + e->sizeX < pos->x) {
                continue;
            }

            if (pos->z < e->z - e->sizeZ || e->z + e->sizeZ < pos->z) {
                continue;
            }

            if (pos->y < e->y - e->sizeY || e->y < pos->y) {
                continue;
            }

            D_800B2194_collisionPos[0] = pos->x;
            D_800B2194_collisionPos[1] = pos->y;
            D_800B2194_collisionPos[2] = pos->z;
            if (Collision_DiagonalDistance_80077518(e->shape, D_800B2194_collisionPos, e, out) > 0) {
                continue;
            }

            pos->floorObj = i;
        } else if ((f & 0xF000) == 0x2000) {
            if (pos->x < e->x - e->sizeX || e->x + e->sizeX < pos->x) {
                continue;
            }

            if (pos->z < e->z - e->sizeZ || e->z + e->sizeZ < pos->z) {
                continue;
            }

            if (pos->y < e->y - e->sizeY || e->y < pos->y) {
                continue;
            }

            D_800B2194_collisionPos[0] = pos->x;
            D_800B2194_collisionPos[1] = pos->y;
            D_800B2194_collisionPos[2] = pos->z;
            if (Ground_TestShape_8004F8A4(e->shape & 0xFF, e, D_800B2194_collisionPos, r) == 0) {
                continue;
            }

            if (pos->y < e->y - r[1]) {
                continue;
            }

            if (e->y < pos->y) {
                continue;
            }

            pos->floorObj = i;
        } else if ((f & 0xF000) == 0) {
            if (pos->x < e->x - e->sizeX || e->x + e->sizeX < pos->x) {
                continue;
            }

            if (pos->z < e->z - e->sizeZ || e->z + e->sizeZ < pos->z) {
                continue;
            }

            if (pos->y < e->y - e->sizeY) {
                continue;
            }

            if (e->y < pos->y) {
                continue;
            }

            pos->floorObj = i;
        }
    }

    return 0;
}
