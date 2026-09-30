#include "ctx.h"
#include "player.h"

typedef struct Struct80056694 {
    char unk00[0x24];
    u16 unk24;
    char unk26[0x2];
    s32 unk28;
    u16 unk2C;
    char unk2E[0x9A - 0x2E];
    s16 unk9A;
    char unk9C[0x2];
    s16 unk9E;
    char unkA0[0x4];
    s16 unkA4;
} Struct80056694;

typedef struct Struct80057084 {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char unk30[0xA4 - 0x30];
    s16 unkA4;
} Struct80057084;

extern s32 func_8005656C(Struct80057084 *, s32, s32, s32, s32);
extern s32 func_800565E4(Struct80056694 *, s32, s32, s32, s32);
extern Player D_800EC2A0_player;

s32 func_800567D8(Struct80057084 *arg0, s32 arg1, s32 arg2, s16 arg3) {
    if (func_8005656C(arg0, arg0->unk24, arg0->unk28, arg0->unk2C, arg3) != 0) {
        return 0;
    }
    return func_800565E4((Struct80056694 *)arg0, arg1, arg2,
                         (s16)(D_800EC2A0_player.posX - ((Struct80056694 *)arg0)->unk24),
                         (s16)(D_800EC2A0_player.posZ - ((Struct80056694 *)arg0)->unk2C));
}
