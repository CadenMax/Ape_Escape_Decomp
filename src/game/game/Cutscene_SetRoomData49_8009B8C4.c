#include "ctx.h"

extern s32 D_800F5B6C_cutsceneRoomData49;

// Room_Enter: stores the room file's chunk-49 pointer in D_800F5B6C_cutsceneRoomData49 (D_800F5B60_cutsceneReq +0xC), which the cutscene module (bns.000000) passes to Cutscene_LoadText_8013A910.
void Cutscene_SetRoomData49_8009B8C4(s32 data) {
    D_800F5B6C_cutsceneRoomData49 = data;
}
