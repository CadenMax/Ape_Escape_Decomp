#include "ctx.h"

typedef struct {
    char pad[0xF2];
    u16 unkF2;
    u16 unkF4;
} StructAAA;

extern StructAAA *D_800B4DC8_curMonkey;
extern void func_800355FC(s32 arg0);

void func_800386B4(void) {
    s32 temp1;
    s32 temp2;

    temp2 = D_800B4DC8_curMonkey->unkF4;
    temp1 = D_800B4DC8_curMonkey->unkF2;
    D_800B4DC8_curMonkey->unkF2 = temp2;
    D_800B4DC8_curMonkey->unkF4 = temp1;
    func_800355FC(temp1);
}
