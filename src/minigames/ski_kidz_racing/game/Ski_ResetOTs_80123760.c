#include "ctx.h"

extern u32 D_80142C28_otBufs[];
extern u16 D_801403F8_raceFlags;
extern u32 *D_80140418_ot2Bufs;
extern u32 *D_8014041C_ot2Buf1;
extern u32 *D_801403A4_curOt;
extern s16 D_801403D0_bufIdx;
extern u32 *D_80140340_curOt2;
extern void ClearOTag(u32 *, s32);

void Ski_ResetOTs_80123760(void) {
    ClearOTag(D_80142C28_otBufs, 0x440);
    ClearOTag(D_80142C28_otBufs + 0x440, 0x440);

    if (D_801403F8_raceFlags & 0x400) {
        ClearOTag(D_80140418_ot2Bufs, 0x440);
        ClearOTag(D_8014041C_ot2Buf1, 0x440);
    }

    D_801403A4_curOt = D_80142C28_otBufs;
    D_801403D0_bufIdx = 0;
    D_80140340_curOt2 = D_80140418_ot2Bufs;
}
