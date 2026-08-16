#include "ctx.h"

typedef struct {
    char pad[0x114];
    s32 unk114;
    s32 unk118;
    s32 unk11C;
    s32 unk120;
    s32 unk124;
    s32 unk128;
} Struct800EC2A0;

extern Struct800EC2A0 D_800EC2A0;
extern s32 func_80046638(s32 arg0, s32 arg1, s32 arg2);

s32 func_800669FC(s32 arg0) {
    s32 dx;
    s32 dz;
    s32 len;

    dx = (D_800EC2A0.unk120 - D_800EC2A0.unk114) / 64;
    dz = (D_800EC2A0.unk128 - D_800EC2A0.unk11C) / 64;
    len = func_80046638(dx, 0, dz) * 64;
    if (arg0 < len) {
        D_800EC2A0.unk120 = D_800EC2A0.unk114 + (dx * arg0) / (len / 64);
        D_800EC2A0.unk128 = D_800EC2A0.unk11C + (dz * arg0) / (len / 64);
        return len;
    }
    return 0;
}
