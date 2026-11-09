#include "ctx.h"
#include "libgpu.h"
#include "ski.h"

// Data other files use too (declared in their headers), defined in the file that owns it.
u32 *D_80140340_curOt2 = 0;
u32 *D_801403A4_curOt = 0;
s16 D_801403D0_bufIdx = 0;

void Ski_ResetOTs_80123760(void) {
    ClearOTag(D_80142C28_otBufs, 0x440);
    ClearOTag(D_80142C28_otBufs + 0x440, 0x440);

    if (D_801403F8_raceFlags & SKI_RACE_MATCH_RACE) {
        ClearOTag(D_80140418_ot2Bufs, 0x440);
        ClearOTag(D_8014041C_ot2Buf1, 0x440);
    }

    D_801403A4_curOt = D_80142C28_otBufs;
    D_801403D0_bufIdx = 0;
    D_80140340_curOt2 = D_80140418_ot2Bufs;
}
