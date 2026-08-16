#include "ctx.h"

typedef struct {
    u8 pad[0x812E];
    u16 unk812E;
} UnkEC410;

extern UnkEC410 D_800EC410;

s32 func_800339AC(void) {
    s32 ret;

    ret = 0;
    if ((D_800EC410.unk812E == 0x29) || (D_800EC410.unk812E == 0x43) || (D_800EC410.unk812E == 0x35)) {
        ret = 1;
    }
    return ret;
}
