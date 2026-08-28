#include "ctx.h"

typedef struct UnkStruct80051EB8 {
    u8 pad0[0x1C];
    s16 unk1C[4];
    s32 unk24[3];
    u8 pad30[0xE0 - 0x30];
    s32 unkE0;
} UnkStruct80051EB8;

extern void func_80072078(void *);
extern void func_8007CE24(void *);

void func_80051E54(UnkStruct80051EB8 *arg0) {
    u32 temp_v0;

    if ((arg0->unkE0 & 0x4002) == 0x4000) {
        func_80072078(arg0->unk24);
        temp_v0 = arg0->unkE0 | 2;
        arg0->unkE0 = temp_v0;
        if ((temp_v0 >> 0x1B) & 1) {
            func_8007CE24(arg0->unk1C);
        }
    }
}
