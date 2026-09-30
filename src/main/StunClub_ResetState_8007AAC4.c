#include "ctx.h"

typedef struct {
    u8 pad00[0x24];
    s32 unk24;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0x48 - 0x2E];
    s16 unk48;
    s16 unk4A;
    s32 unk4C;
    s32 unk50;
} Struct800F51E0;

extern Struct800F51E0 D_800F51E0_gadgets;

// // Resets the Stun Club state gadgets+0x24..+0x50 (angle/speed/accel +0x28..+0x2C = 0, +0x48 = -1, +0x4A = 0x1000); Gadget_Switch runs it when switching to gadget 0 from another gadget.
void StunClub_ResetState_8007AAC4(void) {
    D_800F51E0_gadgets.unk48 = -1;
    D_800F51E0_gadgets.unk24 = 0;
    D_800F51E0_gadgets.unk28 = 0;
    D_800F51E0_gadgets.unk2A = 0;
    D_800F51E0_gadgets.unk2C = 0;
    D_800F51E0_gadgets.unk4A = 0x1000;
    D_800F51E0_gadgets.unk4C = 0;
    D_800F51E0_gadgets.unk50 = 0;
}
