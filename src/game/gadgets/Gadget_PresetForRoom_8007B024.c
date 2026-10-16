#include "ctx.h"
#include "game.h"
#include "gadget.h"

extern Gadgets D_800F51E0_gadgets;
extern Game D_800EC410_game;
extern s8 D_800F526B_gadgetButtonCross;

extern s32 Gadget_SaveLoadout_8007CA38(s32);

s32 Gadget_PresetForRoom_8007B024(s32 heldGadget) {
    s32 ret;

    ret = heldGadget;
    Gadget_SaveLoadout_8007CA38(heldGadget);
    D_800F51E0_gadgets.buttons[0] = -1;
    D_800F51E0_gadgets.buttons[1] = -1;
    D_800F51E0_gadgets.buttons[2] = -1;
    D_800F51E0_gadgets.buttons[3] = -1;

    switch (D_800EC410_game.room) {
    case 0x5C:
        D_800F526B_gadgetButtonCross = 2;
        ret = 2;
        break;
    case 0x5D:
        D_800F526B_gadgetButtonCross = 3;
        ret = 3;
        break;
    case 0x5E:
        D_800F526B_gadgetButtonCross = 4;
        ret = 4;
        break;
    case 0x5F:
        D_800F526B_gadgetButtonCross = 5;
        ret = 5;
        break;
    case 0x60:
        D_800F526B_gadgetButtonCross = 6;
        ret = 6;
        break;
    case 0x61:
        D_800F526B_gadgetButtonCross = 7;
        ret = 7;
        break;
    case 0x62:
        D_800F526B_gadgetButtonCross = 0;
        ret = 0;
        break;
    case 0x63:
    case 0x64:
        ret = 0;
        D_800F51E0_gadgets.buttons[0] = 0;
        D_800F51E0_gadgets.buttons[3] = 1;
        break;
    case 0x65:
        ret = 0;
        D_800F51E0_gadgets.buttons[1] = 3;
        D_800F51E0_gadgets.buttons[2] = 7;
        D_800F51E0_gadgets.buttons[3] = 1;
        D_800F51E0_gadgets.slingAmmoFlash = 9;
        D_800F51E0_gadgets.buttons[0] = 0;
        D_800F51E0_gadgets.slingAmmoGuided = 5;
        break;
    case 0x66:
        ret = 0;
        D_800F51E0_gadgets.buttons[1] = 2;
        D_800F51E0_gadgets.buttons[2] = 4;
        D_800F51E0_gadgets.buttons[0] = 0;
        D_800F51E0_gadgets.buttons[3] = 1;
        break;
    case 0x67:
        ret = 0;
        D_800F51E0_gadgets.buttons[1] = 6;
        D_800F51E0_gadgets.buttons[2] = 7;
        D_800F51E0_gadgets.buttons[0] = 0;
        D_800F51E0_gadgets.buttons[3] = 1;
        break;
    }
    return ret;
}