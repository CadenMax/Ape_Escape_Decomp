#include "ctx.h"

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

typedef struct {
    u8 pad[0x8210];
    Node *nodes;
    s32 unk8214;
    s16 *grid;
    u8 pad821C[0x82A8 - 0x821C];
    s32 width;
    s32 unk82AC;
    s32 hx;
    s32 hz;
} UnkEC410;

extern UnkEC410 D_800EC410;
extern Node *D_800B8DB4;
extern s16 *D_800B8DB0;

Node *func_8004F708(s16 *p) {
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

    hx = D_800EC410.hx;
    if (-hx < p[0] && p[0] < hx) {
        hz = D_800EC410.hz;
        if (-hz < p[2] && p[2] < hz) {
            if (p[1] <= 0) {
                goto start;
            }
        }
    }
    return 0;
start:
    D_800B8DB4 = D_800EC410.nodes;
    D_800B8DB0 = D_800EC410.grid;
    gx = (p[0] + hx) / 512;
    gz = (p[2] + hz) / 512;
    y = -p[1] / 512;
    k = D_800B8DB0[D_800EC410.width * gz + gx];
    if (k < 0) {
        return 0;
    }
    idx = k;
    n = (Node *)(idx * 20 + (s32)D_800B8DB4);
    t = n->y;
    res = 0;
    goto test;
body:
    if (y < D_800B8DB4[idx].y) {
        goto done;
    }
    n = &D_800B8DB4[idx];
    if (n->y + n->h / 512 - 1 >= y) {
        goto found;
    }
    idx = n->next;
    if (idx < 0) {
        goto done;
    }
    n = (Node *)(idx * 20 + (s32)D_800B8DB4);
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
