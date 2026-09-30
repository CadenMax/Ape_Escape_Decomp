#include "ctx.h"

typedef struct {
    s16 x;
    s16 z;
    s16 unk4;
    s16 unk6;
} Vec2s;

extern s32 func_8002FC40(s32);
extern void Matrix_Identity_8004639C(void *);
extern void func_80030710(s32, void *);
extern void func_800300D0(void *, Vec2s *, Vec2s *);
extern void func_80030200(Vec2s *, Vec2s *);

void GalaxyMonkey_TurnToward_8013C514(Vec2s *a, Vec2s *b, s32 c) {
    s32 cross;
    s32 ang;

    if ((((a->x * b->x) + (a->z * b->z)) >> 12) < func_8002FC40(c)) {
        Matrix_Identity_8004639C((void *)0x1F800000);
        cross = ((a->x * b->z) - (a->z * b->x)) / 4096;
        ang = -c;
        if (cross <= 0) {
            ang = c;
        }
        func_80030710(ang, (void *)0x1F800000);
        func_800300D0((void *)0x1F800000, b, b);
    } else {
        *b = *a;
    }
    func_80030200(b, b);
}
