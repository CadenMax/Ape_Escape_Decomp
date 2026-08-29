#include "ctx.h"

typedef struct Unk8013F80C {
    char pad[0x74];
    s32 unk74;
} Unk8013F80C;

extern void func_8006E614(s32, s32, s32, s32);
extern void func_80058344(Unk8013F80C *, s32, s32);

void func_8013F80C(Unk8013F80C *arg0) {
    s32 temp_s0;

    temp_s0 = arg0->unk74;
    func_8006E614(temp_s0, 0xC8, 4, 0x645050);
    func_80058344(arg0, temp_s0, 0xC8);
}
