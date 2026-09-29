#include "ctx.h"

typedef struct {
    u16 vx;
    s16 vxh;
    u16 vy;
    s16 vyh;
    u16 vz;
    s16 vzh;
    long pad;
} UVec;

typedef struct Unk80035390 {
    char pad0[0xF2];
    u16 unkF2;
    u16 unkF4;
    char padF6[0x22E - 0xF6];
    u8 unk22E;
} Unk80035390;

extern Unk80035390 *D_800B4DC8_curMonkey;
extern void func_80034F18(u16 arg0, UVec *arg1);
extern s32 func_8003475C(VECTOR *, VECTOR *);
extern s32 Vec_Distance_800346A4(VECTOR *, VECTOR *);
extern int abs(int);

void func_80035390(void) {
    VECTOR sp10;
    VECTOR sp20;
    s32 dist;
    s32 diff;

    func_80034F18(D_800B4DC8_curMonkey->unkF2, (UVec *)&sp10);
    func_80034F18(D_800B4DC8_curMonkey->unkF4, (UVec *)&sp20);
    dist = Vec_Distance_800346A4(&sp10, &sp20);
    diff = func_8003475C(&sp10, &sp20);
    if (dist != 0) {
        if (abs((diff * 100) / dist) < 0xB) {
            goto ok;
        }
    }
    D_800B4DC8_curMonkey->unk22E = 0;
    return;
ok:
    if (sp20.vy > sp10.vy) {
        D_800B4DC8_curMonkey->unk22E = 1;
        return;
    }
    D_800B4DC8_curMonkey->unk22E = 2;
}
