#include "ctx.h"

typedef struct {
    u8 d[64];
} P64;

typedef struct {
    u8 pad0[0x5EA];
    u8 level;                           // "LEVEL" in the debug overlay (Banana_GameDrawDebug_80106298)
    u8 pad5EB;
    P64 *pattern;                       // current dance pattern (array of 8-byte steps)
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
    switch ((D_80116388_levelPatterns[h->level])[r]) {
    case 0:
        r = func_80107840();
        k = r % 4;
        h->pattern = &D_80115E68_patternSet0[k];
        break;
    case 1:
        r = func_80107840();
        k = r % 4;
        h->pattern = &D_80115FA8_patternSet1[k];
        break;
    case 2:
        r = func_80107840();
        k = r % 4;
        h->pattern = &D_801160E8_patternSet2[k];
        break;
    case 3:
        k = func_80107840() % 3;
        h->pattern = &D_80116228_patternSet3[k];
        break;
    }
}
