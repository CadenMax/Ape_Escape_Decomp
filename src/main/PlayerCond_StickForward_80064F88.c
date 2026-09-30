#include "ctx.h"

typedef struct Struct1F800000 {
    u8 unk0[0x5C];
    u16 unk5C;
    u16 unk5E[11];
    u16 unk74;
} Struct1F800000;

#define D_1F800000 (*(Struct1F800000 *)0x1F800000)

s32 PlayerCond_StickForward_80064F88(void) {
    u16 temp;
    s32 ret;

    temp = D_1F800000.unk74;
    ret = 0;
    if ((s16) temp >= 0xB51) {
        ret = D_1F800000.unk5C > 0;
    }
    return ret;
}
