#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Obj8013E384 {
    u8 pad[0xB4];
    s32 unkB4;
    s32 unkB8;
    u8 pad2[0x24];
    s32 unkE0;
} Obj8013E384;

extern s32 func_8013E334(void);
extern s32 func_80058240(Obj8013E384 *, s32, s32, s32, s32, s32, s32);

void func_8013E384(Obj8013E384 *arg0, Vec3s *arg1, Vec3s *arg2) {
    s32 flag;

    if ((arg0->unkE0 & 1) != (flag = 1)) {
        if (func_8013E334() != 0) {
            arg0->unkE0 = arg0->unkE0 | flag;
            return;
        }
        arg0->unkB4 = func_80058240(arg0, 0xC8, arg1->x, arg1->y, arg1->z, flag, 0x203);
        arg0->unkB8 = func_80058240(arg0, 0xC8,
            (s16) ((arg1->x + arg2->x * 2) / 3),
            (s16) ((arg1->y + arg2->y * 2) / 3),
            (s16) ((arg1->z + arg2->z * 2) / 3), flag, 0x203);
    }
}
