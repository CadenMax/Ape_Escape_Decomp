#include "ctx.h"

typedef struct {
    s32 unk0;
    u8 pad[0x145];
    u8 unk149;
} StructBD10;

extern StructBD10 D_800BBD10_messageObjs;

// Room_Enter: D_800BBD10_messageObjs.count = 0 and D_800BBD10_messageObjs.unk149 = 0 (the up-to-4-entry animated-object list drawn by MessageObj_DrawAll_80071A58).
void MessageObj_ClearAll_80071600(void) {
    D_800BBD10_messageObjs.unk0 = 0;
    D_800BBD10_messageObjs.unk149 = 0;
}
