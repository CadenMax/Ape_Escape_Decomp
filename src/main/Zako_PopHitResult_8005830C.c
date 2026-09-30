#include "ctx.h"

typedef struct UnkSub58 {
    char pad0[0x2C];
    u32 unk2C;
} UnkSub58;

#define SLOT(o, i) (*(UnkSub58 **)((u8 *)(o) + ((i) << 2) + 0xB4))

u32 Zako_PopHitResult_8005830C(void *arg0, s32 arg1) {
    u32 var_v1;

    if (SLOT(arg0, arg1) != 0) {
        var_v1 = SLOT(arg0, arg1)->unk2C >> 0x1C;
    } else {
        var_v1 = 0;
    }
    SLOT(arg0, arg1) = 0;
    return var_v1;
}
