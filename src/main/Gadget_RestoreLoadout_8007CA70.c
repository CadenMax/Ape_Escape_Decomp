#include "ctx.h"

typedef struct {
    u8 pad[0x88];
    u8 unk88;
    u8 unk89;
    u8 unk8A;
    u8 unk8B;
    u8 unk8C;
    u8 unk8D;
    u8 unk8E;
    u8 unk8F;
    u8 unk90;
} Struct800F51E0;

extern Struct800F51E0 D_800F51E0_gadgets;
extern u8 D_800EC392_heldGadget;

void Gadget_RestoreLoadout_8007CA70(void) {
    D_800F51E0_gadgets.unk88 = D_800F51E0_gadgets.unk8C;
    D_800F51E0_gadgets.unk89 = D_800F51E0_gadgets.unk8D;
    D_800F51E0_gadgets.unk8A = D_800F51E0_gadgets.unk8E;
    D_800F51E0_gadgets.unk8B = D_800F51E0_gadgets.unk8F;
    D_800EC392_heldGadget = D_800F51E0_gadgets.unk90;
}
