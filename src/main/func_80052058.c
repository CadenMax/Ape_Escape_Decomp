#include "ctx.h"

typedef struct {
    u8 unk0[0x18];
    s32 unk18;
    s32 unk1C;
} StructE7894;

typedef struct {
    u8 unk0[0x824C];
    s32 unk824C;
} StructEC410;

extern StructE7894 *D_800E7894;
extern StructEC410 D_800EC410;

extern s32 func_80052008(s32);
extern void func_80015BC0(s32, s32);

void func_80052058(s32 arg0, s32 arg1) {
    StructE7894 *table;
    s32 idx;

    table = D_800E7894;
    idx = func_80052008(arg1);
    if (idx != -1) {
        func_80015BC0(arg0, D_800EC410.unk824C + table[idx].unk18);
    }
}
