#include "ctx.h"

typedef struct {
    u8 pad0[0x1C];
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
    u8 pad1F[0x24 - 0x1F];
    u16 unk24;
    u16 pad26;
    u16 unk28;
} Struct800EC060;

typedef struct {
    u8 pad[0x3C0];
    u16 field3C0;
    u16 field3C2;
    u16 field3C4;
    u16 field3C6;
} StructRegs;

extern Struct800EC060 D_800EC060_roomGrid;
extern void func_80031650(u8 arg0, u8 arg1, u8 arg2);

// // Applies the room fog: SetFarColor with D_800EC060_roomGrid +0x1C..+0x1E and copies fog scale/start +0x24/+0x28 into scratchpad +0x3C0/+0x3C2 (clut offset +0x3C4 and +0x3C6 zeroed). Callers: Room_Enter, Title_Main, MemCard_Init, MonkeyBook_Init.
void Room_ApplyFog_80032418(void) {
    u16 scale;
    u16 start;
    StructRegs *regs = (StructRegs *)0x1F800000;

    func_80031650(D_800EC060_roomGrid.unk1C, D_800EC060_roomGrid.unk1D, D_800EC060_roomGrid.unk1E);
    scale = D_800EC060_roomGrid.unk24;
    start = D_800EC060_roomGrid.unk28;
    regs->field3C6 = 0;
    regs->field3C4 = 0;
    regs->field3C0 = scale;
    regs->field3C2 = start;
}
