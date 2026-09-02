#include "ctx.h"

typedef struct {
    u8 pad[0x26];
    u8 unk26;
    u8 unk27;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u16 unk2E;
} Struct801806C0;

extern Struct801806C0 D_801806C0;
extern u8 D_80140192;
extern void func_80133BB8(u8, u8);

void func_80132648(void) {
    Struct801806C0 *p;
    u16 t;
    u16 u;
    s32 q;
    s32 a;
    s32 b;
    s32 x;

    p = &D_801806C0;
    if (p->unk26 != 0) {
        t = D_80140192;
        if (t == p->unk28) {
            D_80140192 = 0;
            p->unk26 = 0;
        } else {
            q = p->unk28;
            q = (p->unk2A * D_80140192) / q;
            D_80140192 = t + 1;
            func_80133BB8(q, q);
        }
    }
    if (p->unk27 != 0) {
        u = D_80140192;
        if (u == p->unk28) {
            D_80140192 = 0;
            p->unk27 = 0;
        } else {
            x = p->unk28 - D_80140192;
            a = (p->unk2C * x) / p->unk28;
            b = (p->unk2E * x) / p->unk28;
            D_80140192 = u + 1;
            func_80133BB8(a, b);
        }
    }
}
