#include "ctx.h"

typedef struct Unk800F51E0 {
    s8 unk0[0x88];
    s8 unk88[4];
    s8 pad8C[8];
    s16 unk94;
    s16 unk96;
} Unk800F51E0;

typedef struct Unk800B2314 {
    s16 unk0;
    s16 unk2;
} Unk800B2314;

extern s8 D_800EC392_heldGadget;
extern Unk800F51E0 D_800F51E0_gadgets;
extern Unk800B2314 D_800B2314_hudGadgetPos[4];

void Hud_ResetGadgetCursor_80081A10(void) {
    s32 id;
    s32 x;
    s32 y;
    s32 i;

    id = D_800EC392_heldGadget;
    x = 0x148;
    y = 0x48;
    for (i = 0; i < 4; i++) {
        if (D_800F51E0_gadgets.unk88[i] == id) {
            x = D_800B2314_hudGadgetPos[i].unk0 - 0x18;
            y = D_800B2314_hudGadgetPos[i].unk2 - 0x17;
            break;
        }
    }
    D_800F51E0_gadgets.unk94 = x;
    D_800F51E0_gadgets.unk96 = y;
}
