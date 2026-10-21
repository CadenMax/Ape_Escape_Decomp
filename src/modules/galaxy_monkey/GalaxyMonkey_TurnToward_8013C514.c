#include "ctx.h"

typedef struct {
    s16 x;
    s16 z;
    s16 unk4;
    s16 unk6;
} Vec2s;

extern s32 rcos(s32);
extern void Matrix_Identity_8004639C(void *);
extern void RotMatrixZ(s32, void *);
extern void ApplyMatrixSV(void *, Vec2s *, Vec2s *);
extern void VectorNormalSS(Vec2s *, Vec2s *);

void GalaxyMonkey_TurnToward_8013C514(Vec2s *a, Vec2s *b, s32 c) {
    s32 cross;
    s32 ang;

    if ((((a->x * b->x) + (a->z * b->z)) >> 12) < rcos(c)) {
        Matrix_Identity_8004639C((void *)0x1F800000);
        cross = ((a->x * b->z) - (a->z * b->x)) / 4096;
        ang = -c;

        if (cross <= 0) {
            ang = c;
        }

        RotMatrixZ(ang, (void *)0x1F800000);
        ApplyMatrixSV((void *)0x1F800000, b, b);
    } else {
        *b = *a;
    }

    VectorNormalSS(b, b);
}
