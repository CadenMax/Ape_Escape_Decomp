// collision_tail.c: the tail of collision.c: the room object under a shape, the area at a point and the
// shape filter, 0x80079328-0x80079B68, Collision_FindObjUnder .. Collision_ShapeFilter in address order.
// The link layout shows one original file from Ground_CountQuery at 0x80071D80 to Collision_ShapeFilter
// (0x80071D80-0x80079B68; nop padding on both sides: 1 word after MessageObj_DrawAll, 2 before
// Transition_Update at 0x80079B70, no boundary in between; its rodata D_800A5E00_strCollisionSetError ..
// starts on a 16-byte boundary and ends in 12 bytes of padding before D_800A5FB0, and its data
// D_800B2190_collisionProbes .. and bss D_800BBE60_collisionNodes .. start on 16-byte boundaries); it is
// split in four only because no single compiler setting of this build reproduces all of it:
// Collision_Update, several shape tests and Collision_FindObjUnder need -mhard-float (the loop-invariant
// hoisting pin), Item_Collect needs the first scheduling pass off (-fno-schedule-insns) and
// Collision_QuerySurface the default register count. All four parts use GNU as. This part builds with 2.8.1
// -O2 -G0 -mhard-float.
#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

// A CollisionShape as Collision_FindObjUnder_80079328 reads it.
typedef struct FindPos {
    s32 x;
    s32 y;
    s32 z;
    u8 padC[0x34 - 0xC];
    s16 floorObj;                       // CollisionShape.floorObj
} FindPos;

// The area box Room_AreaAt_80079858 leaves at 0x1F8003D4.
typedef struct AreaHit {
    u16 unk0;
    s16 unk2;                           // the box unk1C, which kind 9 multiplies its push direction by (RoomObjKind09_AreaPush_8008A590; roomobj.h:34-41)
    s16 colFlags;                       // box colFlags of the area box found
    s16 surface;                        // box surface of the area box found
    s16 x;                              // box x of the area box found
    s16 y;                              // box y (its base: y grows down, the box spans y - sizeY .. y) of the area box found
    s16 z;                              // box z of the area box found
    s16 sizeX;                          // box sizeX of the area box found
    s16 sizeY;                          // box sizeY of the area box found
    s16 sizeZ;                          // box sizeZ of the area box found
    s16 unk14;                          // box unk2A * 0x1000 (unk16/unk18: unk2C/unk2E * 0x1000), the kind-9 push direction (RoomObjKind09_AreaPush_8008A590; roomobj.h:52-58)
    s16 unk16;
    s16 unk18;
} AreaHit;

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern s32 *D_800B2194_collisionPos;

extern s32 Ground_ShapeHalfCylinder_8004FFE8(s16, s16 *, s32 *, s32 *);
extern s32 Ground_LyingTubeHeight_800500F8(s16, s16 *, s32 *, s32 *);
extern s32 Collision_DiagonalDistance_80077518(s32, s32 *, RoomObj *, s32 *);
extern s32 Ground_TestShape_8004F8A4(s32, RoomObj *, s32 *, s32 *);

s32 Collision_FindObjUnder_80079328(FindPos *pos, s16 mode) {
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

s32 Room_AreaAt_80079858(s32 x, s32 y, s32 z) {
    AreaHit *out;
    RoomObj *box;
    s16 i;
    s32 ret;
    s16 f;
    s16 d;
    s16 baseY;
    s16 h;
    s16 v;
    s32 fl;
    s16 fd;

    out = (AreaHit *)0x1F8003D4;
    ret = 0;
    out->unk0 = 0;
    out->unk2 = 0;
    out->colFlags = 0;
    out->surface = 0;
    out->x = 0;
    out->y = 0;
    out->z = 0;
    out->sizeX = 0;
    out->sizeY = 0;
    out->sizeZ = 0;
    out->unk14 = 0;
    out->unk16 = 0;
    out->unk18 = 0;
    D_800EC410_game.areaObj = -1;

    for (i = D_800EC410_game.roomObjCount - 1; i >= 0; i--) {
        box = &D_800EC410_game.roomObjs[i];
        fl = box->kind;
        f = fl;
        if ((f & 0xFF) != 9) continue;

        if (x < box->x - box->sizeX) continue;

        if (box->x + box->sizeX < x) continue;

        if (z < box->z - box->sizeZ) continue;

        if (box->z + box->sizeZ < z) continue;

        if (y < box->y - box->sizeY) continue;
        baseY = box->y;
        h = box->sizeY;

        if (box->y < y) continue;
        f = (f & 0xF00) << 4;
        out->sizeY = h;
        fd = baseY - h;
        d = fd;
        if (d <= y && y - 0x40 < d) {
            v = 2;
        } else {
            d = fd;
            if (y - 0x40 < d) {
                v = 0;
            } else {
                v = 0; if (d > y - 0xC0) v = 1;
            }
        }

        out->unk0 = f | v;
        out->unk2 = box->unk1C;
        out->colFlags = box->colFlags;
        out->surface = box->surface;
        out->x = box->x;
        out->y = box->y;
        out->z = box->z;
        out->sizeX = box->sizeX;
        out->sizeZ = box->sizeZ;
        out->unk14 = box->unk2A * 0x1000;
        out->unk16 = box->unk2C * 0x1000;
        out->unk18 = box->unk2E * 0x1000;
        ret = out->unk0;
        D_800EC410_game.areaObj = i;
        break;
    }

    return ret;
}

// Shape filter for Collision_QuerySurface_80078CFC and Ground_RoomObjHeight_8004DF58 by Game.queryMode and colFlags & 0x8000: shapes 1/5-8 and cylinder sub-types 0x36/0x4E-0x51 count only when flagged (mode 0), or only flagged/unflagged pairs match (mode 2); mode 1 accepts all.
s32 Collision_ShapeFilter_80079A88(s32 shape, s16 flagged) {
    u16 needsFlag;
    u16 lo;
    s32 hi;

    needsFlag = 0;

    if (D_800EC410_game.queryMode == 1) {
        return 1;
    }

    lo = shape & 0xFF;
    hi = shape & 0xF000;
    if (hi == 0x1000 || hi == 0x5000 || hi == 0x6000 || hi == 0x7000 || hi == 0x8000) {
        needsFlag = 1;
    } else if (hi == 0x3000 && ((lo >= 0x4E && lo <= 0x51) || lo == 0x36)) {
        needsFlag = 1;
    }

    if (D_800EC410_game.queryMode == 0) {
        if (needsFlag != 0 && flagged == 0) return 0;
    } else if ((needsFlag != 0 && flagged == 0) || (needsFlag == 0 && flagged != 0)) {
        return 0;
    }

    return 1;
}
