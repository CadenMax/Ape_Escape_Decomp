#include "ctx.h"

typedef struct Struct800564AC {
    char unk00[0x28];
    s32 unk28;
    char unk2C[0x96 - 0x2C];
    s16 unk96;
} Struct800564AC;

extern s16 func_80056C78(Struct800564AC *arg0, s32 arg1, s32 arg2, s32 arg3);

s32 func_800564AC(Struct800564AC *arg0) {
    s32 temp_v0;
    s32 temp_v1;

    temp_v0 = func_80056C78(arg0, 0, 0, 0);
    temp_v1 = arg0->unk28 + arg0->unk96;
    if (temp_v1 < temp_v0) {
        arg0->unk28 = temp_v1;
        return 0;
    }
    arg0->unk28 = temp_v0;
    return 1;
}
