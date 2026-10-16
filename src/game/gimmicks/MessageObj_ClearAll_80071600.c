#include "ctx.h"
#include "roomobj.h"

extern MessageObjs D_800BBD10_messageObjs;

// Room_Enter: D_800BBD10_messageObjs.count = 0 and D_800BBD10_messageObjs.readState = 0 (the up-to-4-entry animated-object list drawn by MessageObj_DrawAll_80071A58).
void MessageObj_ClearAll_80071600(void) {
    D_800BBD10_messageObjs.count = 0;
    D_800BBD10_messageObjs.readState = 0;
}
