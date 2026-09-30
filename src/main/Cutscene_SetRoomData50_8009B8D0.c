#include "ctx.h"

extern s32 D_800F5B70_cutsceneRoomData50;

// Room_Enter: stores the room file's chunk-50 pointer in D_800F5B70_cutsceneRoomData50 (D_800F5B60_cutsceneReq +0x10); the cutscene module copies it to +0xC for scenes 1, 3 and 8.
void Cutscene_SetRoomData50_8009B8D0(s32 data) {
    D_800F5B70_cutsceneRoomData50 = data;
}
