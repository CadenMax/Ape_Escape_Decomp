#include "ctx.h"

typedef struct {
    u8 unk0[3];
    u8 unk3;
    u8 unk4[0x11C];
} StructEBB8;

extern u8 *D_8018070C;
extern u8 *D_80180700;
extern u8 *D_80180704;
extern u8 *D_8017EBA0;
extern StructEBB8 D_8017EBB8[];
extern u8 D_8013FF00[];

u16 func_8012FE88(u8 arg0, u32 arg1, u8 arg2) {
    StructEBB8 *p;
    u8 *q;
    s32 tmp;
    s16 val;

    p = D_8017EBB8;
    p = &p[arg0];
    tmp = D_8018070C[0xE] * D_80180700[1] * D_8017EBA0[p->unk3 + 2];
    q = D_80180704;
    tmp = tmp * q[0xB];
    val = ((tmp >> 14) * D_8013FF00[arg2 + ((arg1 >> 1) & 0x7E)]) >> 7;
    if (q[0xA] != 0) {
        val = (val >> 7) | (q[0xA] << 8);
    }
    return val;
}
