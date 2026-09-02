#include "ctx.h"

typedef struct Unk8013FCE4 {
    u8 unk00[0x24];
    u8 unk24[0x3C];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 unk66[0x18];
    u8 unk7E;
    u8 unk7F[0x4C];
    s8 unkCB;
} Unk8013FCE4;

extern void *func_8013FB38(Unk8013FCE4 *, s32, s32);
extern void func_80056B04(void *, void *, s32);
extern void func_8013FC08(void *, s32, s32);
extern void func_8013FA08(Unk8013FCE4 *);

void func_8013FC30(Unk8013FCE4 *arg0, s32 arg1) {
    s32 temp_s2;
    s32 temp_s3;
    void *temp_v0;

    temp_s3 = (arg0->unk64 * -15) >> 12;
    temp_s2 = (arg0->unk60 * 15) >> 12;
    temp_v0 = func_8013FB38(arg0, arg1, 0);
    if (temp_v0 != 0) {
        func_80056B04(temp_v0, &arg0->unk24, arg0->unkCB);
        func_8013FC08(temp_v0, temp_s3, temp_s2);
    }
    arg0->unk7E = arg1;
    func_8013FC08(arg0, -temp_s3, -temp_s2);
    func_8013FA08(arg0);
}
