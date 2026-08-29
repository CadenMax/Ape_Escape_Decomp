#include "ctx.h"

typedef struct SubStruct8013DC58 {
    u8 unk00[0x18];
} SubStruct8013DC58;

typedef struct Struct8013DC58 {
    u8 unk00[0x60];
    SubStruct8013DC58 unk60;
    s32 unk78;
} Struct8013DC58;

extern u8 D_801413F0[];
extern void func_800702E4(s32 arg0, u8 *arg1, s32 arg2, s32 arg3, SubStruct8013DC58 *arg4);

void func_8013DC58(Struct8013DC58 *arg0) {
    s32 temp;
    SubStruct8013DC58 *sub;

    temp = arg0->unk78;
    sub = &arg0->unk60;
    func_800702E4(temp, D_801413F0, 1, 0, sub);
}
