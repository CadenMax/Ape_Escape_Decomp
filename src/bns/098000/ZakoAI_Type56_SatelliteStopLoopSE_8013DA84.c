#include "ctx.h"

typedef struct Unk8013DA84 {
    u8 unk00[0x7E];
    s8 unk7E;
} Unk8013DA84;

extern void Sound_FreeLoopSlot_800881F8(s32);

void ZakoAI_Type56_SatelliteStopLoopSE_8013DA84(Unk8013DA84 *sat) {
    s8 slot;

    slot = sat->unk7E;
    if (slot != -1) {
        Sound_FreeLoopSlot_800881F8(slot);
        sat->unk7E = -1;
    }
}
