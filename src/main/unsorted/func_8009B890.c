#include "ctx.h"
#include "game.h"

extern CutsceneReq D_800F5B60_cutsceneReq;

void func_8009B890(u8 scene) {
    D_800F5B60_cutsceneReq.state = 1;
    D_800F5B60_cutsceneReq.scene = scene;
}
