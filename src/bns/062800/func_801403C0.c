#include "ctx.h"

typedef struct Struct801403C0 {
    char unk00[0x74];
    s32 unk74;
    s32 unk78;
} Struct801403C0;

extern void func_80140398(s32 arg0, s32 arg1);

void func_801403C0(Struct801403C0 *arg0) {
    s32 temp_s0;

    temp_s0 = arg0->unk78;
    func_80140398(arg0->unk74, 0);
    func_80140398(temp_s0, 0);
}
