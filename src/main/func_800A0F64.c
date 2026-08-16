#include "ctx.h"

typedef struct Struct800F7680 {
    u8 unk00[0x26];
    u8 unk26;
    u8 unk27;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u16 unk2E;
} Struct800F7680;

extern Struct800F7680 D_800F7680;
extern u8 D_800B44E2;

extern void func_800A24C0(s32, s32);

void func_800A0F64(void) {
    Struct800F7680 *p = &D_800F7680;
    u16 count;
    u16 count2;
    s16 dx;
    s16 dy;
    s32 diff;

    if (p->unk26 != 0) {
        count = D_800B44E2;
        if (count == p->unk28) {
            D_800B44E2 = 0;
            p->unk26 = 0;
        } else {
            dx = p->unk2A * D_800B44E2 / p->unk28;
            D_800B44E2 = count + 1;
            func_800A24C0(dx, dx);
        }
    }
    if (p->unk27 != 0) {
        count2 = D_800B44E2;
        if (count2 == p->unk28) {
            D_800B44E2 = 0;
            p->unk27 = 0;
        } else {
            diff = p->unk28 - D_800B44E2;
            dx = p->unk2C * diff / p->unk28;
            dy = p->unk2E * diff / p->unk28;
            D_800B44E2 = count2 + 1;
            func_800A24C0(dx, dy);
        }
    }
}
