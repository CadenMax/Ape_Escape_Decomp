#include "ctx.h"

typedef struct Struct800B4DC8 {
    char unk00[0x24];
    s32 unk24;
    char pad28[0x20C - 0x28];
    s32 unk20C;
    char pad210[0x21C - 0x210];
    s32 unk21C;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;
extern Struct800B4DC8 *D_800B4DB8;

extern s32 func_80033B30(void);
extern void func_80035494(void);
extern s32 Vec_Distance_800346A4(s32 *, s32 *);
extern s32 func_8003457C(void);

void func_80039B50(void) {
    if (func_80033B30() == 0) {
        func_80035494();
    }
    D_800B4DC8_curMonkey->unk20C = Vec_Distance_800346A4(&D_800B4DC8_curMonkey->unk24, &D_800B4DB8->unk24);
    D_800B4DC8_curMonkey->unk21C = func_8003457C();
}
