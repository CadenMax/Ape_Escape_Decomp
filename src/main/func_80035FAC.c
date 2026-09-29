#include "ctx.h"

typedef struct {
    char pad[0xEC];
    s16 unkEC;
    s16 unkEE;
    s16 unkF0;
    s16 unkF2;
    u16 unkF4;
} StructB;

extern StructB *D_800B4DC8_curMonkey;
extern s32 func_80033240(s32 a);

void func_80035FAC(void) {
    D_800B4DC8_curMonkey->unkEC = (s16) D_800B4DC8_curMonkey->unkF4;
    func_80033240(0x35);
}
