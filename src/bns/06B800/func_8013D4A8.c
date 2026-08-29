#include "ctx.h"

typedef struct Unk8013D4A8 {
    u8 unk00[0x80];
    u8 unk80;
    u8 unk81[0xD];
    u8 unk8E;
    u8 unk8F[0x1F];
    s16 unkAE;
} Unk8013D4A8;

void func_8013D4A8(Unk8013D4A8 *arg0) {
    arg0->unk8E = 2;
    arg0->unkAE = 0;
    arg0->unk80 = 2;
}
