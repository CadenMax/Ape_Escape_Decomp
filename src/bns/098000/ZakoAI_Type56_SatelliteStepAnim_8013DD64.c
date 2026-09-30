#include "ctx.h"

typedef struct AnimStep {
    u16 unk0;
    u16 unk2;
} AnimStep;

typedef struct Ent {
    char pad0[0x5C];
    s16 unk5C;
    char pad5E[0x71 - 0x5E];
    u8 unk71;
    char pad72[0x74 - 0x72];
    AnimStep *unk74;
} Ent;

void ZakoAI_Type56_SatelliteStepAnim_8013DD64(Ent *arg0) {
    Ent *e;
    AnimStep *step;
    u16 frame;

    e = arg0;
    frame = e->unk5C + 1;
    step = (AnimStep *)(e->unk71 * sizeof(AnimStep) + (u32)e->unk74);
    e->unk5C = frame;
    if (step->unk2 < frame) {
        e->unk5C = step->unk0;
    }
}
