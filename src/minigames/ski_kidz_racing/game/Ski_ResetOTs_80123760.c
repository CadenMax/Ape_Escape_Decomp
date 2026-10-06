#include "ctx.h"

extern u8 D_80142C28_otBufs[];
extern u16 D_801403F8_raceFlags;
extern u8 *D_80140418_ot2Bufs;
extern u8 *D_8014041C_ot2Buf1;
extern u8 *D_801403A4_curOt;
extern s16 D_801403D0_bufIdx;
extern u8 *D_80140340_curOt2;
extern void func_80125618(u8 *, s32);

void Ski_ResetOTs_80123760(void) {
    func_80125618(D_80142C28_otBufs, 0x440);
    func_80125618(D_80142C28_otBufs + 0x1100, 0x440);
    if (D_801403F8_raceFlags & 0x400) {
        func_80125618(D_80140418_ot2Bufs, 0x440);
        func_80125618(D_8014041C_ot2Buf1, 0x440);
    }
    D_801403A4_curOt = D_80142C28_otBufs;
    D_801403D0_bufIdx = 0;
    D_80140340_curOt2 = D_80140418_ot2Bufs;
}
