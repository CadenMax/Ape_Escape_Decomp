#include "ctx.h"

typedef struct Struct8005650C {
    char unk00[0xE0];
    u32 unkE0;
} Struct8005650C;

extern s32 D_800EC2C8;

s32 func_8005650C(Struct8005650C *arg0, s32 arg1) {
    s32 ret;
    s32 diff;

    ret = 0;
    if (((arg0->unkE0 >> 2) & 1) == 0) {
        diff = D_800EC2C8 - arg1;
        if (diff >= 0) {
            if (diff >= 0x601) {
                goto set;
            }
        } else {
            if ((arg1 - D_800EC2C8) >= 0x601) {
                goto set;
            }
        }
        goto end;
    }
set:
    ret = 1;
end:
    return ret;
}
