#include "ctx.h"
#include "game.h"

typedef struct Unk800F4E70 {
    u8 pad0[4];
    u16 unk4;
    u8 pad6[0x1A];
    s32 unk20;
} Unk800F4E70;

typedef struct Unk800F51E0 {
    u8 pad0[0x18];
    s32 unk18;
    s32 unk1C;
} Unk800F51E0;

typedef struct Unk800E6990 {
    u8 pad0[0x2F];
    u8 unk2F;
    u8 pad30[2];
    u8 unk32;
    u8 pad33[0x13];
    u8 unk46;
} Unk800E6990;

extern Unk800F4E70 D_800F4E70;
extern Unk800F51E0 D_800F51E0_gadgets;
extern Unk800E6990 D_800E6990_cameraCtl;
extern Game D_800EC410;
extern s8 D_800EC392_heldGadget;

extern void func_80046AEC(s32, s32, s16, s32);
extern s32 Radar_CloseUpAvailable_8004690C(void);

// Draws the HUD's shoulder-button hint icons (the "L2" corner) with
// func_80046AEC(icon, ...). The L1 icon depends on the gadget: 6 when
// Radar_CloseUpAvailable (radar close-up), 7 with the Slingshot held (its help
// text: "Press L1 button for targeting"), otherwise 5.
void Hud_DrawButtonHints_80046BE4(void) {
    s32 base;
    s32 mode;
    s32 var_s3;
    s32 var_s2;
    s32 var_s0;
    u8 temp;

    base = 0;
    if (D_800F4E70.unk20 & 8) {
        base = D_800F4E70.unk4;
    }
    base += 0xC8;

    mode = 1;
    if ((D_800EC410.frame & 4) && D_800EC392_heldGadget == 2 && D_800F51E0_gadgets.unk1C == 1 && D_800F51E0_gadgets.unk18 != 0) {
        mode = 2;
    }
    func_80046AEC(mode, 0x18, (s16) base, 0);

    var_s3 = 0x18;
    var_s2 = 0;
    if (D_800E6990_cameraCtl.unk46 == 1 || D_800E6990_cameraCtl.unk32 == 1) {
        var_s3 = 0x2D;
        var_s2 = 1;
    }
    func_80046AEC(4, 0x19, (s16) (base + 0x10), var_s2);

    temp = D_800E6990_cameraCtl.unk2F;
    if (temp != 0) {
        D_800E6990_cameraCtl.unk2F = temp + 0xFF;
        if (temp & 1) {
            func_80046AEC(3, 0x2D, (s16) (base + 0x12), 0);
        }
    }

    var_s0 = 5;
    if (Radar_CloseUpAvailable_8004690C() != 0) {
        var_s0 = 6;
    } else if (D_800EC392_heldGadget == 3) {
        var_s0 = 7;
    }
    func_80046AEC(var_s0, 0x2D, (s16) (base + 0x12), var_s2 ^ 1);
    func_80046AEC(0, var_s3 - 2, (s16) (base + 0xE), 1);
}
