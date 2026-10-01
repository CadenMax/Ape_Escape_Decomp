#include "ctx.h"

typedef struct {
    u8 d[64];
} P64;

typedef struct {
    u8 pad0[0x5EA];
    u8 unk5EA;
    u8 pad5EB;
    P64 *unk5EC;
} Hi;

typedef struct {
    u8 pad0[0x8000];
    Hi hi;
} Obj;

extern s32 func_80107840(void);
extern u8 D_80116388_levelPatterns[][10];
extern P64 D_80115E68_patternSet0[];
extern P64 D_80115FA8_patternSet1[];
extern P64 D_801160E8_patternSet2[];
extern P64 D_80116228_patternSet3[];

void Banana_GamePickPattern_80105590(Obj *o) {
    s32 r;
    s32 k;
    Hi *h;

    r = func_80107840() % 10;
    h = &o->hi;
    switch ((D_80116388_levelPatterns[h->unk5EA])[r]) {
    case 0:
        r = func_80107840();
        k = r % 4;
        h->unk5EC = &D_80115E68_patternSet0[k];
        break;
    case 1:
        r = func_80107840();
        k = r % 4;
        h->unk5EC = &D_80115FA8_patternSet1[k];
        break;
    case 2:
        r = func_80107840();
        k = r % 4;
        h->unk5EC = &D_801160E8_patternSet2[k];
        break;
    case 3:
        k = func_80107840() % 3;
        h->unk5EC = &D_80116228_patternSet3[k];
        break;
    }
}
