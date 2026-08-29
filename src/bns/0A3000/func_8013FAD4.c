#include "ctx.h"

typedef struct Unk8013FAD4Sub {
    u8 pad[0x2C];
    u16 unk2C;
} Unk8013FAD4Sub;

typedef struct Unk8013FAD4 {
    u8 pad0[0x5C];
    s16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    u8 pad81[0x88 - 0x81];
    Unk8013FAD4Sub *unk88;
} Unk8013FAD4;

extern s32 func_8013F2A4(Unk8013FAD4 *arg0);

s32 func_8013FAD4(Unk8013FAD4 *arg0) {
    if (func_8013F2A4(arg0) < 0x4E3) {
        arg0->unk80 = 0xB;
        arg0->unk7F = 0xB;
        arg0->unk5C = arg0->unk88->unk2C;
        return 1;
    }
    return 0;
}
