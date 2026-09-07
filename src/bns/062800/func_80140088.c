#include "ctx.h"

typedef struct Sub80140088 {
    char pad0[0x18];
    u16 unk18;
} Sub80140088;

typedef struct Obj80140088 {
    char pad0[0x5C];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    char pad81[0x88 - 0x81];
    Sub80140088 *unk88;
} Obj80140088;

void func_80140088(Obj80140088 *arg0, s32 arg1) {
    arg0->unk80 = 7;
    if (arg1 != 0) {
        arg0->unk7F = 6;
        arg0->unk5C = arg0->unk88->unk18;
    }
}
