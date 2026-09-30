#include "ctx.h"

typedef struct Unk8013DA84 {
    u8 unk00[0x7E];
    s8 unk7E;
} Unk8013DA84;

extern void Sound_FreeLoopSlot_800881F8(s32);

void ZakoAI_Type56_SatelliteStopLoopSE_8013DA84(Unk8013DA84 *arg0) {
    s8 temp_a0;

    temp_a0 = arg0->unk7E;
    if (temp_a0 != -1) {
        Sound_FreeLoopSlot_800881F8(temp_a0);
        arg0->unk7E = -1;
    }
}
