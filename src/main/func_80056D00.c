#include "ctx.h"

typedef struct UnkStruct80056D00 {
    u8 unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 unk30[0x9A - 0x30];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
} UnkStruct80056D00;

extern u16 D_800AE9D0;
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);

void func_80056D00(UnkStruct80056D00 *arg0, s16 arg1) {
    s32 angle;

    D_800AE9D0 = (D_800AE9D0 * 5) + 1;
    angle = (((D_800AE9D0 >> 8) << 12) / 255) % 4096;
    arg0->unk24 = arg0->unk9A + ((func_8002FB70(angle) * arg1) >> 12);
    arg0->unk2C = arg0->unk9E + ((func_8002FC40(angle) * arg1) >> 12);
    arg0->unk28 = arg0->unk9C;
}
