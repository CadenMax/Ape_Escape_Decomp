#include "ctx.h"

typedef struct Unk6A20 {
    u8 pad00[0x24];
    u8 unk24[0x46 - 0x24];
    u16 unk46;
    u8 pad48[0x70 - 0x48];
    u16 unk70;
    u8 pad72[0xC8 - 0x72];
    u8 unkC8;
    u8 padC9[0xE0 - 0xC9];
    u32 unkE0;
} Unk6A20;

extern void Model_PoseBones_800157A0(void *, s32);
extern void func_800518CC(void *);
extern void func_800516F8(void *);
extern void func_80051760(void *);

void func_80051A48(Unk6A20 *arg0) {
    if (((arg0->unkE0 >> 13) & 1) && (arg0->unkC8 != 0)) {
        func_800518CC(arg0);
        Model_PoseBones_800157A0(arg0, 3);
        func_800516F8(arg0);
    }
    if (arg0->unk70 != 0xFFFF) {
        func_80051760(arg0);
    }
}
