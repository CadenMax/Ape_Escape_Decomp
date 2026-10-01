#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern void func_80030200(Vec3s *src, Vec3s *dst);

s16 Vec_DotXZ_800348EC(Vec3s *a, Vec3s *b) {
    Vec3s na;
    Vec3s nb;
    s32 dot;

    func_80030200(a, &na);
    func_80030200(b, &nb);
    dot = (na.x * nb.x) + (na.z * nb.z);
    return dot / 4096;
}
