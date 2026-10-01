#include "ctx.h"
#include "game.h"

extern CutsceneReq D_800F5B60_cutsceneReq;

void Cutscene_IsActive_8009B880(u8 scene) {
    __asm__ volatile(
        "lui $2, %%hi(D_800F5B60_cutsceneReq)\n"
        "\tlbu $2, %%lo(D_800F5B60_cutsceneReq)($2)\n"
        "\tjr $31"
        :
        :
    );
    D_800F5B60_cutsceneReq.state = 1;
    D_800F5B60_cutsceneReq.scene = scene;
}
