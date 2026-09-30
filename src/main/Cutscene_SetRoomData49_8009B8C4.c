#include "ctx.h"

extern s32 D_800F5B6C;

// Room_Enter: stores the room file's chunk-49 pointer in D_800F5B6C (D_800F5B60_cutsceneReq +0xC), which the cutscene module passes to func_8013A910.
void Cutscene_SetRoomData49_8009B8C4(s32 arg0) {
    D_800F5B6C = arg0;
}
