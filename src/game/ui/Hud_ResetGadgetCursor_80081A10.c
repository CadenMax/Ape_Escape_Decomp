#include "ctx.h"
#include "gadget.h"

typedef struct Unk800B2314 {
    s16 x;                              // centre x of gadget button slot i (the 32x32 button sprites are drawn at x - 0x10)
    s16 y;                              // centre y of gadget button slot i (sprites drawn at y - 0x10)
} Unk800B2314;

extern s8 D_800EC392_heldGadget;
extern Gadgets D_800F51E0_gadgets;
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
        if (D_800F51E0_gadgets.buttons[i] == id) {
            x = D_800B2314_hudGadgetPos[i].x - 0x18;
            y = D_800B2314_hudGadgetPos[i].y - 0x17;
            break;
        }
    }

    D_800F51E0_gadgets.cursorX = x;
    D_800F51E0_gadgets.cursorY = y;
}
