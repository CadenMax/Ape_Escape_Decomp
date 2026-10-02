#include "ctx.h"
#include "zako.h"

typedef struct SubEntry {
    s16 x;                              // patrol point x
    s16 y;                              // patrol point y
    s16 z;                              // patrol point z
    s16 unk6;
} SubEntry;

extern void ZakoAI_Type0A_Clamp_8013D968(s32 *, s32, s32);
extern s32 Zako_WalkToXZ_80055AC0(Zako *, s32, s32, s32);

s32 ZakoAI_Type0A_MoveToPathPoint_8013DBAC(Zako *z, s16 speed) {
    s32 dy;
    SubEntry *pt;

    pt = (SubEntry *)z->path + z->pathIdx;
    dy = pt->y - z->posY;
    ZakoAI_Type0A_Clamp_8013D968(&dy, 0xA, -0xA);
    z->velY = (s16) dy;
    return Zako_WalkToXZ_80055AC0(z, pt->x, pt->z, speed) != 0;
}
