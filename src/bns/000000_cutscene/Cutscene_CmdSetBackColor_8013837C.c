#include "ctx.h"
#include "roomgrid.h"

extern void SetBackColor(s32 r, s32 g, s32 b);

void Cutscene_CmdSetBackColor_8013837C(s32 cmd, RoomColour *src) {
    D_800EC060_roomGrid.backColour = *src;
    SetBackColor(D_800EC060_roomGrid.backColour.r, D_800EC060_roomGrid.backColour.g, D_800EC060_roomGrid.backColour.b);
}
