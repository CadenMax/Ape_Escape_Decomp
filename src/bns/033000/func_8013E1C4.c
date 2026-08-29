#include "ctx.h"

typedef struct Unk8013E1C4 {
    u8 unk00[0x7F];
    u8 unk7F;
} Unk8013E1C4;

extern void func_8013E174(Unk8013E1C4 *arg0, s32 arg1, s32 arg2);

void func_8013E1C4(Unk8013E1C4 *arg0) {
    switch (arg0->unk7F) {
    case 0:
        func_8013E174(arg0, 0x10, 0x2E);
        break;
    case 1:
        func_8013E174(arg0, 5, 0x12);
        break;
    }
}
