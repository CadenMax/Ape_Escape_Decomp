#include "ctx.h"
#include "roomobj.h"

// Init: starts in state unk8.
s32 func_8013DD50(SpawnEntry *spawn) {
    spawn->unk6 = 0;
    spawn->state = spawn->unk8;
    return 0;
}
