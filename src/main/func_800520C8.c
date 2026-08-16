#include "ctx.h"

typedef struct StructE7894 {
    u8 pad0[0x1C];
    s32 unk1C;
} StructE7894;

typedef struct StructEC410 {
    u8 pad0[0x824C];
    s32 unk824C;
} StructEC410;

typedef struct Struct520C8 {
    u8 pad0[0x18];
    s32 unk18;
} Struct520C8;

extern StructE7894 *D_800E7894;
extern StructEC410 D_800EC410;
extern s32 func_80052008(s32);

s32 func_800520C8(Struct520C8 *arg0, s32 arg1) {
    StructE7894 *table;
    s32 idx;
    u16 *p;
    u16 *q;

    table = D_800E7894;
    idx = func_80052008(arg1);
    if (idx == -1) {
        return 0;
    }
    p = (u16 *)(D_800EC410.unk824C + table[idx].unk1C);
    q = p + 2;
    arg0->unk18 = (s32)(q + (*p * 2));
    return (s32)q;
}
