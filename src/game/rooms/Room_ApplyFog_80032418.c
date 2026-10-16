#include "ctx.h"
#include "roomgrid.h"

typedef struct {
    u8 pad[0x3C0];
    u16 field3C0;
    u16 field3C2;
    u16 field3C4;
    u16 field3C6;
} StructRegs;

extern void SetFarColor(u8 arg0, u8 arg1, u8 arg2);

// Applies the room fog: SetFarColor with D_800EC060_roomGrid +0x1C..+0x1E and copies fog scale/start +0x24/+0x28 into scratchpad +0x3C0/+0x3C2 (clut offset +0x3C4 and +0x3C6 zeroed). Callers: Room_Enter, Title_Main, LevelSelect_Main, CardMenu_Init, MonkeyBook_Init.
void Room_ApplyFog_80032418(void) {
    u16 scale;
    u16 start;
    StructRegs *regs = (StructRegs *)0x1F800000;

    SetFarColor(D_800EC060_roomGrid.fogColour.r, D_800EC060_roomGrid.fogColour.g, D_800EC060_roomGrid.fogColour.b);
    scale = D_800EC060_roomGrid.fogScale;
    start = D_800EC060_roomGrid.fogStart;
    regs->field3C6 = 0;
    regs->field3C4 = 0;
    regs->field3C0 = scale;
    regs->field3C2 = start;
}
