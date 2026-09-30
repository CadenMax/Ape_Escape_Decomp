#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern void func_80030200(Vec3s *src, Vec3s *dst);

s16 Vec_DotXZ_800348EC(Vec3s *arg0, Vec3s *arg1) {
    Vec3s sp10;
    Vec3s sp18;
    s32 dot;

    func_80030200(arg0, &sp10);
    func_80030200(arg1, &sp18);
    dot = (sp10.x * sp18.x) + (sp10.z * sp18.z);
    return dot / 4096;
}
