#include "ctx.h"
#include "game.h"

extern CutsceneReq D_800F5B60_cutsceneReq;

void Cutscene_SetRoomData_8009B8A8(s32 data) {
    *(s32 *)&D_800F5B60_cutsceneReq = 0;
    D_800F5B60_cutsceneReq.objects = (void *)data;
    D_800F5B60_cutsceneReq.text = 0;
    D_800F5B60_cutsceneReq.text50 = 0;
}
