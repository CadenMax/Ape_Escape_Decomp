#include "ctx.h"
#include "game.h"
#include "roomobj.h"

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

extern Game D_800EC410_game;
extern Node *D_800B8DB4_groundNodes;
extern s16 *D_800B8DB0_groundGrid;
extern s32 D_800AF3CC_groundSlopeX;
extern s32 D_800AF3D0_groundSlopeZ;
extern Result *D_800AF3C4_hitRecord;
extern Plat *D_800AF3C8;
extern s32 (*D_800AF260_groundShapes[])(s32, s16 *, Pos *, s32 *);

extern void Ground_CountQuery_80071D80(void);
extern s32 RoomObj_QuadrantBit_80088A94(s16, s16);
extern s32 Ground_RoomObjHeight_8004DF58(RoomObj *, s32, s32, s32);
extern s32 Room_AreaAt_80079858(s32, s32, s32);

s32 Ground_FindFloor_8004D8E0(s32 x, s32 y, s32 z) {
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
    RoomObj *o;
    s32 r;
    s32 d;
    s32 w;

    Ground_CountQuery_80071D80();
    bestNode = -1;
    hx = D_800EC410_game.gridHalfX;
    if (!(-hx < x && x < hx && -(hz = D_800EC410_game.gridHalfZ) < z && z < hz)) {
        D_800EC410_game.queryMode = 0;
        D_800EC410_game.skipAreaFloor = 0;
        return 0x7FFF;
    }
    floor = 0x7FFF;
    if (y <= 0) {
        D_800AF3D0_groundSlopeZ = 0;
        D_800AF3CC_groundSlopeX = 0;
        c3C = 0;
        c38 = 0;
        c44 = 0;
        c40 = 0;
        D_800B8DB4_groundNodes = D_800EC410_game.floorNodes;
        D_800B8DB0_groundGrid = D_800EC410_game.areaGrid;
        gx = (x + hx) / 512;
        gz = (z + hz) / 512;
        ny = -y / 512;
        pos.y = y;
        pos.x = (x + hx) - gx * 512 - 0x100;
        pos.z = (z + hz) - gz * 512 - 0x100;
        k = D_800B8DB0_groundGrid[D_800EC410_game.gridW * gz + gx];
        if (k >= 0) {
            idx = k;
            found = -1;
            dist = 0x200;
            if (D_800B8DB4_groundNodes[idx].y <= ny) {
                for (;;) {
                    for (;;) {
                        ty = D_800B8DB4_groundNodes[idx].type;
                        out[0] = -(D_800B8DB4_groundNodes[idx].y << 9);
                        if (D_800AF260_groundShapes[ty](ty, D_800B8DB4_groundNodes[idx].box, &pos, out) == 0) {
                            if (D_800B8DB4_groundNodes[idx].y < ny) {
                                break;
                            }
                            goto done;
                        }
                        dist = out[0];
                        bestNode = idx;
                        found = D_800B8DB4_groundNodes[idx].y;
                        if (D_800B8DB4_groundNodes[idx].next < 0) {
                            break;
                        }
                        t = (dist < 0x200) ? 1 : dist / 512;
                        if (found + t != D_800B8DB4_groundNodes[D_800B8DB4_groundNodes[idx].next].y) {
                            break;
                        }
                        if (dist <= 0x100) {
                            break;
                        }
                        idx = D_800B8DB4_groundNodes[idx].next;
                    }
                    idx = D_800B8DB4_groundNodes[idx].next;
                    if (idx < 0) {
                        break;
                    }
                    if (ny < D_800B8DB4_groundNodes[idx].y) {
                        break;
                    }
                }
            }
        done:
            if (found >= 0) {
                floor = -(found << 9) - dist;
                c38 = D_800AF3CC_groundSlopeX;
                c3C = D_800AF3D0_groundSlopeZ;
            }
        }
    }
    prev = 0x7FFF;
    best = prev;
    if (found >= 0 && floor < y) {
        y = floor;
    }
    bestObj = -1;
    mask = RoomObj_QuadrantBit_80088A94(x, z);
    for (;;) {
        for (i = D_800EC410_game.roomObjCount - 1; i >= 0; i--) {
            o = (RoomObj *)(i * 0x38 + (s32)D_800EC410_game.roomObjs);
            if (!(o->areaMask & mask)) continue;
            if (D_800EC410_game.floorIgnoreObj == i) continue;
            if (o->flags & 0x8000) continue;
            r = Ground_RoomObjHeight_8004DF58(o, x, y, z);
            if (r == 0) continue;
            d = D_800EC410_game.roomObjs[i].y - r;
            if (d < best) {
                c40 = D_800AF3CC_groundSlopeX;
                c44 = D_800AF3D0_groundSlopeZ;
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
    if (D_800EC410_game.skipAreaFloor == 0) {
        Room_AreaAt_80079858(x, y, z);
        if (D_800EC410_game.areaObj >= 0) {
            w = D_800EC410_game.roomObjs[D_800EC410_game.areaObj].kind & 0xF00;
            if (w == 0x400 || w == 0x500) {
                d = D_800AF3C8->unkA - D_800AF3C8->unk10;
                if (d < best) {
                    bestObj = D_800EC410_game.areaObj;
                    best = d;
                    c40 = 0;
                    c44 = 0;
                }
            }
        }
    }
    D_800EC410_game.queryMode = 0;
    D_800EC410_game.skipAreaFloor = 0;
    if (best < floor) {
        if (bestObj < 0) {
            goto fail;
        }
        D_800AF3C4_hitRecord->unk0 = 1;
        D_800AF3C4_hitRecord->unk2 = bestObj;
        D_800AF3C4_hitRecord->unk4 = D_800EC410_game.roomObjs[bestObj].shape;
        D_800AF3C4_hitRecord->unk6 = D_800EC410_game.roomObjs[bestObj].kind;
        D_800AF3C4_hitRecord->unk8 = D_800EC410_game.roomObjs[bestObj].colFlags;
        D_800AF3C4_hitRecord->unkA = D_800EC410_game.roomObjs[bestObj].surface;
        D_800AF3C4_hitRecord->unkC = c40;
        D_800AF3C4_hitRecord->unkE = c44;
        return best;
    }
    if (bestNode < 0) {
    fail:
        return 0x7FFF;
    }
    D_800AF3C4_hitRecord->unk0 = 0;
    D_800AF3C4_hitRecord->unk2 = bestNode;
    D_800AF3C4_hitRecord->unk4 = *(u16 *)&D_800B8DB4_groundNodes[bestNode].type;
    D_800AF3C4_hitRecord->unk6 = 0;
    D_800AF3C4_hitRecord->unk8 = D_800B8DB4_groundNodes[bestNode].unkC;
    D_800AF3C4_hitRecord->unkA = D_800B8DB4_groundNodes[bestNode].unkE;
    D_800AF3C4_hitRecord->unkC = c38;
    D_800AF3C4_hitRecord->unkE = c3C;
    return floor;
}
