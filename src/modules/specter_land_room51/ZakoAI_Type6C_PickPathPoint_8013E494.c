#include "ctx.h"
#include "player.h"

typedef struct Pt8 {
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} Pt8;

typedef struct Ent {
    u8 pad0[0x24];
    u16 x;
    u16 pad24;
    u16 y;
    u16 pad28;
    u16 z;
    u8 pad2E[0x8C - 0x2E];
    u16 pathLen;                        // Zako.pathLen: patrol point count
    u8 pathIdx;                         // Zako.pathIdx: current patrol point
    u8 unk8F;
    Pt8 *path;                          // Zako.path: patrol points
} Ent;

extern Player D_800EC2A0_player;
extern void VectorNormalSS(SVECTOR *, SVECTOR *);

s32 ZakoAI_Type6C_PickPathPoint_8013E494(Ent *self, s32 away) {
    SVECTOR toPlayer;
    SVECTOR toNext;
    SVECTOR toPrev;
    s32 d1;
    s32 d2;
    u16 count;
    s32 idx;
    Pt8 *pts;
    Pt8 *next;
    Pt8 *prev;

    if (self->pathIdx == 0) {
        return 1;
    }

    count = self->pathLen;
    idx = self->pathIdx;
    if (idx == count - 1) {
        return count - 2;
    }

    pts = self->path;
    toPlayer.vx = D_800EC2A0_player.posX - self->x;
    toPlayer.vy = D_800EC2A0_player.posY - self->y;
    toPlayer.vz = D_800EC2A0_player.posZ - self->z;
    next = &pts[idx + 1];
    toNext.vx = next->x - self->x;
    toNext.vy = next->y - self->y;
    toNext.vz = next->z - self->z;
    prev = &pts[idx - 1];
    toPrev.vx = prev->x - self->x;
    toPrev.vy = prev->y - self->y;
    toPrev.vz = prev->z - self->z;
    VectorNormalSS(&toPlayer, &toPlayer);
    VectorNormalSS(&toNext, &toNext);
    VectorNormalSS(&toPrev, &toPrev);
    d1 = ((toPlayer.vx * toNext.vx) + (toPlayer.vz * toNext.vz)) / 4096;
    d2 = ((toPlayer.vx * toPrev.vx) + (toPlayer.vz * toPrev.vz)) / 4096;

    if (away != 0) {
        if (d2 < d1) {
            return self->pathIdx - 1;
        }

        return self->pathIdx + 1;
    }

    if (d2 < d1) {
        return self->pathIdx + 1;
    }

    return self->pathIdx - 1;
}
