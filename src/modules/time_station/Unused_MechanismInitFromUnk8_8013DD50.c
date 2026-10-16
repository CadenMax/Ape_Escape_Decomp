#include "ctx.h"
#include "roomobj.h"

// Sets state to unk8 and clears unk6 (init-shaped; no mechanism table in this module lists it).
s32 Unused_MechanismInitFromUnk8_8013DD50(Mechanism *spawn) {
    spawn->unk6 = 0;
    spawn->state = spawn->unk8;
    return 0;
}
