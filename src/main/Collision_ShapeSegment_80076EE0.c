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
    s32 unk8;
} StructB;

extern Game D_800EC410_game;
extern s32 *D_800B2194_collisionPos;
extern s16 D_800B21AC;
extern s16 D_800B21A8;
extern s16 D_800B21A6;
extern s16 D_800EC2F8_playerFloorObj;
extern void Player_SetSegment_80066EEC(StructA *arg0, s16 *arg1);
extern s32 func_800303E0(s32 arg0);

s32 Collision_ShapeSegment_80076EE0(StructA *arg0, StructB *arg1) {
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

    if (D_800B21AC != 1) {
        return 0;
    }
    limB = 0x40;
    if (D_800EC410_game.playerMode == 6 && D_800B21A8 == D_800B21A6) {
        D_800EC2F8_playerFloorObj = D_800B21A6;
        Player_SetSegment_80066EEC(arg0, &arg0->x1);
        return 0;
    }
    limA = limB;
    dx = arg0->x0 - arg0->x1;
    hx = dx / 2;
    cx = arg0->x1 + hx;
    cy = arg0->y1 + (arg0->y0 - arg0->y1) / 2;
    hz = (arg0->z0 - arg0->z1) / 2;
    cz = arg0->z1 + hz;
    y = D_800B2194_collisionPos[1] - arg1->unk8 + 0x40;
    if (y < cy - 0x40 || cy + 0x40 < y) {
        return 0;
    }
    if (arg0->x0 == arg0->x1) {
        limB = (arg0->z1 - arg0->z0 < 0) ? hz : (arg0->z1 - arg0->z0) / 2;
        ax = (D_800B2194_collisionPos[0] - cx >= 0) ? (u16)D_800B2194_collisionPos[0] - cx : cx - (u16)D_800B2194_collisionPos[0];
        az = (D_800B2194_collisionPos[2] - cz >= 0) ? (u16)D_800B2194_collisionPos[2] - cz : cz - (u16)D_800B2194_collisionPos[2];
        if (ax <= limA && az <= limB) {
            Player_SetSegment_80066EEC(arg0, &arg0->x1);
            D_800EC2F8_playerFloorObj = D_800B21A6;
            return 0;
        }
        return 0;
    } else if (arg0->z0 == arg0->z1) {
        limA = (arg0->x1 - arg0->x0 < 0) ? hx : (arg0->x1 - arg0->x0) / 2;
        ax = (D_800B2194_collisionPos[0] - cx >= 0) ? (u16)D_800B2194_collisionPos[0] - cx : cx - (u16)D_800B2194_collisionPos[0];
        az = (D_800B2194_collisionPos[2] - cz >= 0) ? (u16)D_800B2194_collisionPos[2] - cz : cz - (u16)D_800B2194_collisionPos[2];
        if (ax <= limA && az <= limB) {
            Player_SetSegment_80066EEC(arg0, &arg0->x1);
            D_800EC2F8_playerFloorObj = D_800B21A6;
            return 0;
        }
        return 0;
    } else {
        sx = (dx > 0) ? 1 : -1;
        sgn[0] = sx;
        sz = (arg0->z0 - arg0->z1 > 0) ? 1 : -1;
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
        if (((arg0->x1 - cx < 0) ? cx - arg0->x1 : arg0->x1 - cx) < dist[1]) {
            return 0;
        }
        Player_SetSegment_80066EEC(arg0, &arg0->x1);
        D_800EC2F8_playerFloorObj = D_800B21A6;
    }
    return 0;
}
