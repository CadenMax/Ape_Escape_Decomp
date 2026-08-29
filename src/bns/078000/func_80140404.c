#include "ctx.h"

typedef struct Unk80140404 {
    u8 unk00[32];
} Unk80140404;

extern Unk80140404 *D_800B4E24;

extern void func_80015CE8(Unk80140404 *arg0, s32 arg1);

s32 func_80140404(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    if ((arg2 >= 0) && (arg3 >= 0) && (arg0 >= 0)) {
        func_80015CE8(&D_800B4E24[arg0], arg1);
    }
    return 0;
}
