#include "ctx.h"
#include "game.h"

typedef struct {
    s16 unk0;
    s16 y;
    s16 unk4;
    s16 unk6;
    s16 h;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 next;
    s16 unk12;
} Node;

extern Game D_800EC410_game;
extern Node *D_800B8DB4_groundNodes;
extern s16 *D_800B8DB0_groundGrid;

Node *Ground_FindNode_8004F708(s16 *p) {
    s32 hx;
    s32 hz;
    s32 gx;
    s32 gz;
    s32 y;
    s32 idx;
    Node *res;
    Node *n;
    s32 k;
    s32 t;

    hx = D_800EC410_game.gridHalfX;
    if (-hx < p[0] && p[0] < hx) {
        hz = D_800EC410_game.gridHalfZ;
        if (-hz < p[2] && p[2] < hz) {
            if (p[1] <= 0) {
                goto start;
            }
        }
    }
    return 0;
start:
    D_800B8DB4_groundNodes = D_800EC410_game.floorNodes;
    D_800B8DB0_groundGrid = D_800EC410_game.areaGrid;
    gx = (p[0] + hx) / 512;
    gz = (p[2] + hz) / 512;
    y = -p[1] / 512;
    k = D_800B8DB0_groundGrid[D_800EC410_game.gridW * gz + gx];
    if (k < 0) {
        return 0;
    }
    idx = k;
    n = (Node *)(idx * 20 + (s32)D_800B8DB4_groundNodes);
    t = n->y;
    res = 0;
    goto test;
body:
    if (y < D_800B8DB4_groundNodes[idx].y) {
        goto done;
    }
    n = &D_800B8DB4_groundNodes[idx];
    if (n->y + n->h / 512 - 1 >= y) {
        goto found;
    }
    idx = n->next;
    if (idx < 0) {
        goto done;
    }
    n = (Node *)(idx * 20 + (s32)D_800B8DB4_groundNodes);
    t = n->y;
test:
    if (y != t) {
        goto body;
    }
found:
    res = n;
done:
    return res;
}
