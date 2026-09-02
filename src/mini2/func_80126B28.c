#include "ctx.h"

typedef struct Unk80170F00 {
    u8 pad0[0x26];
    u8 unk26;
    u8 unk27;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u16 unk2E;
} Unk80170F00;

extern Unk80170F00 D_80170F00;
extern u8 D_80135B5E;

extern void func_80128098(u8, u8);

void func_80126B28(void) {
    Unk80170F00 *p;
    u16 cur0;
    s32 x0;
    u16 cur1;
    s32 diff;
    s32 x1;
    s32 y1;

    p = &D_80170F00;
    if (p->unk26 != 0) {
        cur0 = D_80135B5E;
        if (cur0 == p->unk28) {
            D_80135B5E = 0;
            p->unk26 = 0;
        } else {
            x0 = (p->unk2A * D_80135B5E) / p->unk28;
            D_80135B5E = cur0 + 1;
            func_80128098(x0, x0);
        }
    }
    if (p->unk27 != 0) {
        cur1 = D_80135B5E;
        if (cur1 == p->unk28) {
            D_80135B5E = 0;
            p->unk27 = 0;
        } else {
            diff = p->unk28 - D_80135B5E;
            x1 = (p->unk2C * diff) / p->unk28;
            y1 = (p->unk2E * diff) / p->unk28;
            D_80135B5E = cur1 + 1;
            func_80128098(x1, y1);
        }
    }
}
