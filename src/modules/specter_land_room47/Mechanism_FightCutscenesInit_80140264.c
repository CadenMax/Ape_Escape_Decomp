#include "ctx.h"

typedef struct Unk80140264 {
    s16 unk0; // 0x0
    s16 state;                          // Mechanism.state
    s16 unk4; // 0x4
    s16 unk6; // 0x6
    u16 unk8;                           // start state: Init copies it to state; on room load Mechanisms_LoadSaveProgress_8005B338 writes it last, from progress byte 4 (seen in PCSX-Redux, in-game tests round 14)
} Unk80140264;

s32 Mechanism_FightCutscenesInit_80140264(Unk80140264 *e) {
    e->unk6 = 0;
    e->state = e->unk8;
    return 0;
}
