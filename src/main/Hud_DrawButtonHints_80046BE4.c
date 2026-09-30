#include "ctx.h"
#include "game.h"
#include "camera.h"
#include "gadget.h"

typedef struct Unk800F4E70 {
    u8 pad0[4];
    u16 unk4;
    u8 pad6[0x1A];
    s32 unk20;
} Unk800F4E70;

extern Unk800F4E70 D_800F4E70_hudPanels;
extern Gadgets D_800F51E0_gadgets;
extern CameraCtl D_800E6990_cameraCtl;
extern Game D_800EC410_game;
extern s8 D_800EC392_heldGadget;

extern void Hud_DrawIcon_80046AEC(s32, s32, s16, s32);
extern s32 Radar_CloseUpAvailable_8004690C(void);

// Draws the HUD's shoulder-button hint icons (the "L2" corner) with
// Hud_DrawIcon_80046AEC(icon, ...). The L1 icon depends on the gadget: 6 when
// Radar_CloseUpAvailable (radar close-up), 7 with the Slingshot held (its help
// text: "Press L1 button for targeting"), otherwise 5.
void Hud_DrawButtonHints_80046BE4(void) {
    s32 base;
    s32 mode;
    s32 markX;
    s32 aiming;
    s32 icon;
    u8 blink;

    base = 0;
    if (D_800F4E70_hudPanels.unk20 & 8) {
        base = D_800F4E70_hudPanels.unk4;
    }
    base += 0xC8;

    mode = 1;
    if ((D_800EC410_game.frame & 4) && D_800EC392_heldGadget == 2 && D_800F51E0_gadgets.u.radar.hasTarget == 1 && D_800F51E0_gadgets.u.radar.target != 0) {
        mode = 2;
    }
    Hud_DrawIcon_80046AEC(mode, 0x18, (s16) base, 0);

    markX = 0x18;
    aiming = 0;
    if (D_800E6990_cameraCtl.slingshotAim == 1 || D_800E6990_cameraCtl.lookMode == 1) {
        markX = 0x2D;
        aiming = 1;
    }
    Hud_DrawIcon_80046AEC(4, 0x19, (s16) (base + 0x10), aiming);

    blink = D_800E6990_cameraCtl.denyBlink;
    if (blink != 0) {
        D_800E6990_cameraCtl.denyBlink = blink + 0xFF;
        if (blink & 1) {
            Hud_DrawIcon_80046AEC(3, 0x2D, (s16) (base + 0x12), 0);
        }
    }

    icon = 5;
    if (Radar_CloseUpAvailable_8004690C() != 0) {
        icon = 6;
    } else if (D_800EC392_heldGadget == 3) {
        icon = 7;
    }
    Hud_DrawIcon_80046AEC(icon, 0x2D, (s16) (base + 0x12), aiming ^ 1);
    Hud_DrawIcon_80046AEC(0, markX - 2, (s16) (base + 0xE), 1);
}
