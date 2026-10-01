#include "ctx.h"

extern s32 PadSetMainMode_801121AC(s32, s32, s32);
extern s32 PadGetState_80111E40(s32);
extern void func_80110F90(s32);

s32 Banana_PadSetMainModeWait_80101768(void *obj, s32 a, s32 b, s32 c) {
    s32 i;
    for (i = 0; i < 10; i++) {
        if (PadSetMainMode_801121AC(a, b, c)) {
            while (PadGetState_80111E40(a) != 6) {
                func_80110F90(0);
            }
            return 1;
        }
        func_80110F90(0);
    }
    return 0;
}
