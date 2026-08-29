#include "ctx.h"

typedef struct {
    u16 unk00;
    u16 unk02;
    u16 unk04;
    u16 unk06;
    u16 unk08;
    u16 unk0A;
    u16 unk0C;
    u8 pad0E[0x18 - 0x0E];
    u16 unk18;
    u16 unk1A;
    u8 pad1C[0x22 - 0x1C];
    u16 unk22;
    u8 pad24[0x66 - 0x24];
} StructE;

typedef struct {
    u8 unk00;
    u8 unk01;
    u8 unk02;
    u8 pad03[0x0C - 0x03];
    s32 unk0C;
    u8 pad10[0x20 - 0x10];
    u8 unk20;
    u8 pad21[0x120 - 0x21];
} StructP;

extern StructP D_8016F3F8[];
extern StructE D_8016E370[];
extern void func_8012418C(u8, u8);

u8 func_80123F90(s32 arg0) {
    StructP *p;
    StructE *e;
    s32 i;
    s32 id;
    u16 t;

    p = D_8016F3F8;
    p += arg0 & 0xFF;
    for (i = 0; (u8)i < 0x18; i++) {
        e = &D_8016E370[(u8)i];
        id = arg0 & 0xFF;
        t = e->unk00;
        if (t == 1 && e->unk1A == 0 && e->unk06 == id && e->unk22 == p->unk20 &&
            e->unk04 == (p->unk00 & 0xF) && e->unk02 == p->unk02) {
            if (e->unk0C != 0) {
                if (e->unk18 != 0) {
                    e->unk18 = 0;
                } else {
                    e->unk08 = t;
                }
            } else {
                e->unk08 = t;
                e->unk18 = 0;
            }
            func_8012418C(arg0, i);
        }
    }
    p->unk0C += 3;
    return arg0;
}
