#include "ctx.h"
#include "game.h"

typedef struct StructA {
    s16 x0;
    s16 y0;
    s16 z0;
    s16 pad[15];
    s16 x1;
    s16 y1;
    s16 z1;
} StructA;

typedef struct StructB {
    s32 unk0;
    s32 unk4;
    s32 height;                         // 0x08 mover height
} StructB;

extern Game D_800EC410_game;
extern s32 *D_800B2194_collisionPos;
extern s16 D_800B21AC_collisionKind;
extern s16 D_800B21A8_segmentObj;
extern s16 D_800B21A6_collisionHitShape;
extern s16 D_800EC2F8_playerFloorObj;
extern void Player_SetSegment_80066EEC(StructA *arg0, s16 *arg1);
extern s32 func_800303E0(s32 arg0);

s32 Collision_ShapeSegment_80076EE0(StructA *seg, StructB *body) {
    s32 *out = (s32 *)0x1F800124;
    s32 *dist = (s32 *)0x1F80012C;
    s16 limA;
    s16 limB;
    s16 cx;
    s16 cy;
    s16 cz;
    s16 hx;
    s16 hz;
    s16 ax;
    s16 az;
    s16 sgn[2];
    s16 sx;
    s16 sz;
    s32 y;
    s32 dx;
    s32 s;

    if (D_800B21AC_collisionKind != 1) {
        return 0;
    }
    limB = 0x40;
    if (D_800EC410_game.playerMode == 6 && D_800B21A8_segmentObj == D_800B21A6_collisionHitShape) {
        D_800EC2F8_playerFloorObj = D_800B21A6_collisionHitShape;
        Player_SetSegment_80066EEC(seg, &seg->x1);
        return 0;
    }
    limA = limB;
    dx = seg->x0 - seg->x1;
    hx = dx / 2;
    cx = seg->x1 + hx;
    cy = seg->y1 + (seg->y0 - seg->y1) / 2;
    hz = (seg->z0 - seg->z1) / 2;
    cz = seg->z1 + hz;
    y = D_800B2194_collisionPos[1] - body->height + 0x40;
    if (y < cy - 0x40 || cy + 0x40 < y) {
        return 0;
    }
    if (seg->x0 == seg->x1) {
        limB = (seg->z1 - seg->z0 < 0) ? hz : (seg->z1 - seg->z0) / 2;
        ax = (D_800B2194_collisionPos[0] - cx >= 0) ? (u16)D_800B2194_collisionPos[0] - cx : cx - (u16)D_800B2194_collisionPos[0];
        az = (D_800B2194_collisionPos[2] - cz >= 0) ? (u16)D_800B2194_collisionPos[2] - cz : cz - (u16)D_800B2194_collisionPos[2];
        if (ax <= limA && az <= limB) {
            Player_SetSegment_80066EEC(seg, &seg->x1);
            D_800EC2F8_playerFloorObj = D_800B21A6_collisionHitShape;
            return 0;
        }
        return 0;
    } else if (seg->z0 == seg->z1) {
        limA = (seg->x1 - seg->x0 < 0) ? hx : (seg->x1 - seg->x0) / 2;
        ax = (D_800B2194_collisionPos[0] - cx >= 0) ? (u16)D_800B2194_collisionPos[0] - cx : cx - (u16)D_800B2194_collisionPos[0];
        az = (D_800B2194_collisionPos[2] - cz >= 0) ? (u16)D_800B2194_collisionPos[2] - cz : cz - (u16)D_800B2194_collisionPos[2];
        if (ax <= limA && az <= limB) {
            Player_SetSegment_80066EEC(seg, &seg->x1);
            D_800EC2F8_playerFloorObj = D_800B21A6_collisionHitShape;
            return 0;
        }
        return 0;
    } else {
        sx = (dx > 0) ? 1 : -1;
        sgn[0] = sx;
        sz = (seg->z0 - seg->z1 > 0) ? 1 : -1;
        sgn[1] = sz;
        s = sx * sz;
        if (s > 0) {
            out[0] = (D_800B2194_collisionPos[2] + D_800B2194_collisionPos[0] - (cz - cx)) / 2;
            out[1] = (D_800B2194_collisionPos[2] + D_800B2194_collisionPos[0] + (cz - cx)) / 2;
        } else {
            out[0] = (cz + cx - (D_800B2194_collisionPos[2] - D_800B2194_collisionPos[0])) / 2;
            out[1] = (cz + cx + (D_800B2194_collisionPos[2] - D_800B2194_collisionPos[0])) / 2;
        }
        dist[0] = func_800303E0((D_800B2194_collisionPos[2] - out[1]) * (D_800B2194_collisionPos[2] - out[1]) +
                                (D_800B2194_collisionPos[0] - out[0]) * (D_800B2194_collisionPos[0] - out[0]));
        dist[1] = func_800303E0((cz - out[1]) * (cz - out[1]) + (cx - out[0]) * (cx - out[0]));
        if (dist[0] > 0x40) {
            return 0;
        }
        if (((seg->x1 - cx < 0) ? cx - seg->x1 : seg->x1 - cx) < dist[1]) {
            return 0;
        }
        Player_SetSegment_80066EEC(seg, &seg->x1);
        D_800EC2F8_playerFloorObj = D_800B21A6_collisionHitShape;
    }
    return 0;
}
