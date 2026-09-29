#include "ctx.h"

typedef struct UnkB4DB0 {
    u8 unk0[0xA];
    s16 unkA;
    u8 unkC[0x7C];
} UnkB4DB0;

typedef struct UnkB4DC8 {
    u8 unk0[0x7C];
    u8 unk7C;
    u8 unk7D[0x1D];
    s16 unk9A;
    u8 unk9C[0x1AC];
    s32 unk248;
} UnkB4DC8;

extern UnkB4DC8 *D_800B4DC8_curMonkey;
extern UnkB4DB0 *D_800B4DB0;

extern s32 func_80033240(s32 a);
extern u16 func_80032E50(void);

void func_80036320(void) {
    UnkB4DC8 *p;
    u16 val;
    s32 len;

    func_80033240(1);
    val = func_80032E50();
    p = D_800B4DC8_curMonkey;
    len = D_800B4DB0[p->unk7C].unkA;
    p->unk248 &= 0xFFF7FFFF;
    p->unk9A = (len * 2) - ((val * 2) % len);
}
