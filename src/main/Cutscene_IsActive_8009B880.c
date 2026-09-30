#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} UnkF5B60;

extern UnkF5B60 D_800F5B60_cutsceneReq;

void Cutscene_IsActive_8009B880(u8 scene) {
    __asm__ volatile(
        "lui $2, %%hi(D_800F5B60_cutsceneReq)\n"
        "\tlbu $2, %%lo(D_800F5B60_cutsceneReq)($2)\n"
        "\tjr $31"
        :
        :
    );
    D_800F5B60_cutsceneReq.unk0 = 1;
    D_800F5B60_cutsceneReq.unk3 = scene;
}
