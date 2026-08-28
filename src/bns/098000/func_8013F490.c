#include "ctx.h"

typedef struct Struct8013F490 {
    u8 unk00[0x7C];
    s8 unk7C;
} Struct8013F490;

extern void func_800881F8(s32 arg0);

void func_8013F490(Struct8013F490 *arg0) {
    s8 temp;

    temp = arg0->unk7C;
    if (temp != -1) {
        func_800881F8(temp);
    }
    arg0->unk7C = -1;
}
