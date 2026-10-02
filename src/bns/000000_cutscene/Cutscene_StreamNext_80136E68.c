#include "ctx.h"

extern s32 func_80026AF0(s32 arg0, s32 arg1);

s32 Cutscene_StreamNext_80136E68(s32 addr, s32 header) {
    u32 count;

    count = 0;
    while (func_80026AF0(addr, header) != 0) {
        if (count++ > 0x16E360U) {
            return 1;
        }
    }
    return 0;
}
