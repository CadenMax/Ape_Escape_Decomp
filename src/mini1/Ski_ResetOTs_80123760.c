#include "ctx.h"

extern u8 D_80142C28[];
extern u16 D_800BCEC0;
extern u8 *D_800BCEE0;
extern u8 *D_800BCEE4;
extern u8 *D_800BCE6C;
extern s16 D_800BCE98;
extern u8 *D_800BCE08;
extern void func_80125618(u8 *, s32);

void Ski_ResetOTs_80123760(void) {
    func_80125618(D_80142C28, 0x440);
    func_80125618(D_80142C28 + 0x1100, 0x440);
    if (D_800BCEC0 & 0x400) {
        func_80125618(D_800BCEE0, 0x440);
        func_80125618(D_800BCEE4, 0x440);
    }
    D_800BCE6C = D_80142C28;
    D_800BCE98 = 0;
    D_800BCE08 = D_800BCEE0;
}
