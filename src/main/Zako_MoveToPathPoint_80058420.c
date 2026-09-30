#include "ctx.h"
#include "zako.h"

typedef struct Vec16_80058420 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec16_80058420;

extern s16 Zako_MoveToPoint_80055738(Zako *, s16, s16, s16, s32);

s16 Zako_MoveToPathPoint_80058420(Zako *arg0, u8 arg1, s8 arg2, s16 arg3) {
    Vec16_80058420 *temp_v1;

    temp_v1 = &((Vec16_80058420 *)arg0->path)[arg1];
    if (arg2 == 1) {
        return Zako_MoveToPoint_80055738(arg0, temp_v1->unk0, temp_v1->unk2, temp_v1->unk4, (s32) arg3);
    }
    return Zako_MoveToPoint_80055738(arg0, temp_v1->unk0, (s16)arg0->posY, temp_v1->unk4, (s32) arg3);
}
