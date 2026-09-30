#include "ctx.h"
#include "monkey.h"

typedef struct UnkB4DC0 {
    u32 unk0;
    u8 pad4[0x18 - 0x4];
} UnkB4DC0;

typedef struct Vec3i {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

extern UnkB4DC0 *D_800B4DC0;
extern Monkey *D_800B4DC8_curMonkey;
extern s16 D_800B4DD8;

extern s32 func_80033A5C(void);
extern s32 func_8003388C(s16, s16);
extern void func_80034F18(u16, Vec3i *);
extern u16 Vec_Distance_800346A4(s32 *, Vec3i *);
extern void func_800350A0(s16);
extern void func_8003B694(s16, s16);
extern s32 func_80040DB0(s16);
extern void func_80037570(void);

void func_8004004C(void) {
    Vec3i pos;
    u16 i;
    u16 best;
    u16 min;
    u16 d;

    min = 60000;
    if (func_80033A5C() == 0) {
        for (i = 0; i < D_800B4DD8; i++) {
            if (D_800B4DC0[i].unk0 & 0x2000) {
                func_80034F18(i, &pos);
                d = Vec_Distance_800346A4(&D_800B4DC8_curMonkey->posX, &pos);
                if (min > d) {
                    best = i;
                    min = d;
                }
            }
        }
        func_800350A0(best);
        func_8003B694(D_800B4DC8_curMonkey->nodeHistory[1] = func_8003388C(best, 0), D_800B4DC8_curMonkey->nodeHistory[0]);
        if (func_80040DB0(best) == 0) {
            func_80037570();
        }
    }
}
