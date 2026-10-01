// Save_GetName_80096378 - verified byte-identical
#include "ctx.h"
#include "card.h"

extern CardSlot D_800E00D8_save;

// Returns &D_800E00F0_saveName, the save block D_800E00D8_save +0x18 (16 bytes cleared by Save_NewGame).
u8 *Save_GetName_80096378(void) {
    return D_800E00D8_save.name;
}
