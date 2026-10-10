#include "ctx.h"
#include "roomobj.h"

// Sets state to unk8 and clears unk6 (init-shaped; no gimmick table in this module lists it).
s32 func_8013DD50(SpawnEntry *spawn) {
    spawn->unk6 = 0;
    spawn->state = spawn->unk8;
    return 0;
}
