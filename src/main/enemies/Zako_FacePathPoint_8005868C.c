#include "ctx.h"
#include "zako.h"

typedef struct Vec8 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} Vec8;

extern void func_80030200(s16 *a, s16 *b);
extern s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1);

void Zako_FacePathPoint_8005868C(Zako *z, s16 idx) {
    Vec8 *pt;
    s16 *vec;
    s32 angle;

    pt = &((Vec8 *)z->path)[idx];
    vec = &z->dir.vx;
    z->dir.vx = pt->unk0 - z->posX;
    z->dir.vy = 0;
    z->dir.vz = pt->unk4 - z->posZ;
    func_80030200(vec, vec);
    angle = Math_AngleXZ_80046360(z->dir.vx, z->dir.vz) + 0x1000;
    z->heading = angle % 0x1000;
}
