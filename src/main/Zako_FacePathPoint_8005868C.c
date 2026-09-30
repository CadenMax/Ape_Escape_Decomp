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

void Zako_FacePathPoint_8005868C(Zako *arg0, s16 arg1) {
    Vec8 *pt;
    s16 *vec;
    s32 temp;

    pt = &((Vec8 *)arg0->path)[arg1];
    vec = &arg0->dir.vx;
    arg0->dir.vx = pt->unk0 - arg0->posX;
    arg0->dir.vy = 0;
    arg0->dir.vz = pt->unk4 - arg0->posZ;
    func_80030200(vec, vec);
    temp = Math_AngleXZ_80046360(arg0->dir.vx, arg0->dir.vz) + 0x1000;
    arg0->heading = temp % 0x1000;
}
