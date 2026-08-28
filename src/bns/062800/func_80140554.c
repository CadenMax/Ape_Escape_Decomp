#include "ctx.h"

extern u32 D_800EC410;
extern void func_80052058(s32 arg0, s32 arg1);

void func_80140554(s32 arg0) {
    switch (D_800EC410 & 3) {
    case 0:
        func_80052058(arg0, 0x1E);
        break;
    case 1:
        func_80052058(arg0, 0x89);
        break;
    case 2:
        func_80052058(arg0, 0x8B);
        break;
    case 3:
        func_80052058(arg0, 0x8C);
        break;
    }
}
