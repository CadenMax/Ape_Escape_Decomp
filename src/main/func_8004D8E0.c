#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 y;
    s16 unk4;
    s16 box[3];
    s16 unkC;
    s16 unkE;
    s16 next;
    u8 type;
    u8 pad13;
} Node;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xC];
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u8 pad1A[6];
    u16 unk20;
    u8 pad22[0x16];
} Obj;

typedef struct {
    u8 pad[0x8210];
    Node *nodes;
    Obj *objs;
    s16 *grid;
    u8 pad821C[0x828C - 0x821C];
    u16 nobjs;
    u8 pad828E[0x8298 - 0x828E];
    s16 unk8298;
    u8 pad829A[2];
    s16 unk829C;
    s16 unk829E;
    s16 unk82A0;
    u8 pad82A2[0x82A8 - 0x82A2];
    s32 width;
    s32 unk82AC;
    s32 hx;
    s32 hz;
} UnkEC410;

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
} Result;

typedef struct {
    u8 pad[0xA];
    s16 unkA;
    u8 padC[4];
    s16 unk10;
} Plat;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Pos;

extern UnkEC410 D_800EC410;
extern Node *D_800B8DB4;
extern s16 *D_800B8DB0;
extern s32 D_800AF3CC;
extern s32 D_800AF3D0;
extern Result *D_800AF3C4;
extern Plat *D_800AF3C8;
extern s32 (*D_800AF260[])(s32, s16 *, Pos *, s32 *);

extern void func_80071D80(void);
extern s32 func_80088A94(s16, s16);
extern s32 func_8004DF58(Obj *, s32, s32, s32);
extern s32 func_80079858(s32, s32, s32);

s32 func_8004D8E0(s32 x, s32 y, s32 z) {
    s32 out[2];
    Pos pos;
    s32 floor;
    s16 bestNode;
    s32 c38;
    s32 c3C;
    s32 c40;
    s32 c44;
    s32 hx;
    s32 hz;
    s32 gx;
    s32 gz;
    s32 ny;
    s32 k;
    s32 idx;
    s32 found;
    s32 dist;
    s32 prev;
    s32 best;
    s16 bestObj;
    s32 mask;
    s16 i;
    s16 t;
    s32 ty;
    Obj *o;
    s32 r;
    s32 d;
    s32 w;

    func_80071D80();
    bestNode = -1;
    hx = D_800EC410.hx;
    if (!(-hx < x && x < hx && -(hz = D_800EC410.hz) < z && z < hz)) {
        D_800EC410.unk829E = 0;
        D_800EC410.unk82A0 = 0;
        return 0x7FFF;
    }
    floor = 0x7FFF;
    if (y <= 0) {
        D_800AF3D0 = 0;
        D_800AF3CC = 0;
        c3C = 0;
        c38 = 0;
        c44 = 0;
        c40 = 0;
        D_800B8DB4 = D_800EC410.nodes;
        D_800B8DB0 = D_800EC410.grid;
        gx = (x + hx) / 512;
        gz = (z + hz) / 512;
        ny = -y / 512;
        pos.y = y;
        pos.x = (x + hx) - gx * 512 - 0x100;
        pos.z = (z + hz) - gz * 512 - 0x100;
        k = D_800B8DB0[D_800EC410.width * gz + gx];
        if (k >= 0) {
            idx = k;
            found = -1;
            dist = 0x200;
            if (D_800B8DB4[idx].y <= ny) {
                for (;;) {
                    for (;;) {
                        ty = D_800B8DB4[idx].type;
                        out[0] = -(D_800B8DB4[idx].y << 9);
                        if (D_800AF260[ty](ty, D_800B8DB4[idx].box, &pos, out) == 0) {
                            if (D_800B8DB4[idx].y < ny) {
                                break;
                            }
                            goto done;
                        }
                        dist = out[0];
                        bestNode = idx;
                        found = D_800B8DB4[idx].y;
                        if (D_800B8DB4[idx].next < 0) {
                            break;
                        }
                        t = (dist < 0x200) ? 1 : dist / 512;
                        if (found + t != D_800B8DB4[D_800B8DB4[idx].next].y) {
                            break;
                        }
                        if (dist <= 0x100) {
                            break;
                        }
                        idx = D_800B8DB4[idx].next;
                    }
                    idx = D_800B8DB4[idx].next;
                    if (idx < 0) {
                        break;
                    }
                    if (ny < D_800B8DB4[idx].y) {
                        break;
                    }
                }
            }
        done:
            if (found >= 0) {
                floor = -(found << 9) - dist;
                c38 = D_800AF3CC;
                c3C = D_800AF3D0;
            }
        }
    }
    prev = 0x7FFF;
    best = prev;
    if (found >= 0 && floor < y) {
        y = floor;
    }
    bestObj = -1;
    mask = func_80088A94(x, z);
    for (;;) {
        for (i = D_800EC410.nobjs - 1; i >= 0; i--) {
            o = (Obj *)(i * 0x38 + (s32)D_800EC410.objs);
            if (!(o->unk20 & mask)) continue;
            if (D_800EC410.unk8298 == i) continue;
            if (o->unk18 & 0x8000) continue;
            r = func_8004DF58(o, x, y, z);
            if (r == 0) continue;
            d = D_800EC410.objs[i].unk2 - r;
            if (d < best) {
                c40 = D_800AF3CC;
                c44 = D_800AF3D0;
                bestObj = i;
                best = d;
                if (best < y) {
                    y = best - 0x20;
                }
                break;
            }
        }
        if (best == prev) {
            break;
        }
        prev = best;
    }
    if (D_800EC410.unk82A0 == 0) {
        func_80079858(x, y, z);
        if (D_800EC410.unk829C >= 0) {
            w = D_800EC410.objs[D_800EC410.unk829C].unk12 & 0xF00;
            if (w == 0x400 || w == 0x500) {
                d = D_800AF3C8->unkA - D_800AF3C8->unk10;
                if (d < best) {
                    bestObj = D_800EC410.unk829C;
                    best = d;
                    c40 = 0;
                    c44 = 0;
                }
            }
        }
    }
    D_800EC410.unk829E = 0;
    D_800EC410.unk82A0 = 0;
    if (best < floor) {
        if (bestObj < 0) {
            goto fail;
        }
        D_800AF3C4->unk0 = 1;
        D_800AF3C4->unk2 = bestObj;
        D_800AF3C4->unk4 = D_800EC410.objs[bestObj].unk10;
        D_800AF3C4->unk6 = D_800EC410.objs[bestObj].unk12;
        D_800AF3C4->unk8 = D_800EC410.objs[bestObj].unk14;
        D_800AF3C4->unkA = D_800EC410.objs[bestObj].unk16;
        D_800AF3C4->unkC = c40;
        D_800AF3C4->unkE = c44;
        return best;
    }
    if (bestNode < 0) {
    fail:
        return 0x7FFF;
    }
    D_800AF3C4->unk0 = 0;
    D_800AF3C4->unk2 = bestNode;
    D_800AF3C4->unk4 = *(u16 *)&D_800B8DB4[bestNode].type;
    D_800AF3C4->unk6 = 0;
    D_800AF3C4->unk8 = D_800B8DB4[bestNode].unkC;
    D_800AF3C4->unkA = D_800B8DB4[bestNode].unkE;
    D_800AF3C4->unkC = c38;
    D_800AF3C4->unkE = c3C;
    return floor;
}
