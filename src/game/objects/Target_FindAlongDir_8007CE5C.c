#include "ctx.h"

extern SVECTOR *D_800F52B0_targets[32];
extern s32 VectorNormalSS(SVECTOR *, SVECTOR *);
extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);

SVECTOR *Target_FindAlongDir_8007CE5C(VECTOR *pos, SVECTOR *ref, s32 limit) {
    SVECTOR v;
    s32 i;
    s32 d;
    s32 best;
    s32 idx;
    SVECTOR **tbl;

    i = 0;
    best = 0x40000000;
    idx = -1;
    tbl = D_800F52B0_targets;
    // goto loop: as a for/do-while loop, loop.c strength-reduces tbl[i] into a walking pointer; needed for the byte match
loop:
    if (tbl[i] != 0) {
        v.vx = tbl[i]->vx - pos->vx;
        v.vy = tbl[i]->vy - pos->vy;
        v.vz = tbl[i]->vz - pos->vz;
        d = VectorNormalSS(&v, &v);
        if (Vec_Length_80046638(v.vx - ref->vx, (v.vy - ref->vy) >> 1, v.vz - ref->vz) < limit && d < best) {
            // do/while(0): shifts register allocation priority (best/idx get s2/s3); needed for the byte match
            do {
                best = d;
            } while (0);

            idx = i;
        }
    }

    i++;
    if (i < 32) goto loop;

    if (idx != -1) {
        return D_800F52B0_targets[idx];
    }

    return 0;
}
