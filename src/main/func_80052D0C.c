#include "ctx.h"

extern s8 D_800E78A2;

// sets D_800E78A2 (D_800E7890_zakoCtl+0x12), the trigger func_80057CD0 (generator mode 3) consumes
void func_80052D0C(s8 arg0) {
    D_800E78A2 = arg0;
}
