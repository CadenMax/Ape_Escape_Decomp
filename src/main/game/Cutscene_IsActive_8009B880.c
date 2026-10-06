#include "ctx.h"
#include "game.h"

extern CutsceneReq D_800F5B60_cutsceneReq;

u8 Cutscene_IsActive_8009B880(void) {
    return D_800F5B60_cutsceneReq.state;
}
