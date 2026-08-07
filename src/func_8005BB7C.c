#include "ctx.h"

typedef struct Entry18 {
    s16 unk0;
    s16 unk2;
    u8 unk4[0x14];
} Entry18;

typedef struct UnkC410 {
    u8 pad0[0x8228];
    Entry18 *unk8228;
} UnkC410;

extern UnkC410 D_800EC410;

s16 func_8005BB7C(s32 arg0) {
    if (arg0 < 0) {
        return -1;
    }
    return D_800EC410.unk8228[arg0].unk2;
}
