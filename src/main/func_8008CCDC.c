#include "ctx.h"

typedef struct {
    char pad[0x82C2];
    s16 unk82C2;
} Struct800EC410;

extern Struct800EC410 D_800EC410;

extern void func_8008C7D0();
extern void func_8008C4A0(s32 arg0, s32 arg1);

void func_8008CCDC(s32 a0, ...)
{
    s32 temp_s1;

    temp_s1 = D_800EC410.unk82C2;
    D_800EC410.unk82C2 = 1;
    func_8008C7D0();
    func_8008C4A0(0, 0);
    D_800EC410.unk82C2 = temp_s1;
}
