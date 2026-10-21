#include "ctx.h"
#include "game.h"
#include "tag24.h"
#include "gadget.h"

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    s16 x, y;
    u16 uv;
    u16 clut;
    u32 wh;
} Sprt;

extern Game D_800EC410_game;
extern Gadgets D_800F51E0_gadgets;
extern u32 D_800B27F4_slingAmmoIconUVs[];
extern s8 D_800EC392_heldGadget;
extern s16 D_800F527C_ammoPanelIn;
extern Sprt *Hud_DrawTwoDigits_80081A7C(s32 x, s32 y, s32 n, Sprt *p);

void Hud_DrawSlingshotAmmo_8008146C(void) {
    Sprt *p;
    u32 *ot;
    s32 x;
    s32 i;
    s32 y;
    s32 n;

    ot = (u32 *)((u8 *)&((OtBuf *)D_800EC410_game.db[0].ot)[D_800EC410_game.bufIdx] + 0x4000);
    p = D_800EC410_game.prim;
    x = D_800F51E0_gadgets.ammoPanelX;

    for (i = 0, y = 0x5A; i < 3; i++, y += 12) {
        p->code = 0x65;
        p->len = 5;
        p->mode = 0xE100021A;
        p->x = x + 0x15;
        p->y = y;
        *(u32 *)&p->uv = D_800B27F4_slingAmmoIconUVs[i];
        p->wh = 0x100010;
        addPrim24(ot, p);
        p++;

        switch (i) {
        case 1:
            n = D_800F51E0_gadgets.slingAmmoFlash;
            break;
        case 2:
            n = D_800F51E0_gadgets.slingAmmoGuided;
            break;
        default:
            n = -1;
            break;
        }

        p = Hud_DrawTwoDigits_80081A7C(x + 0x25, y + 3, n, p);

        if (i == D_800F51E0_gadgets.slingAmmoType) {
            p->uv = 0xA040;
            p->len = 5;
            p->mode = 0xE100021A;
            p->code = 0x67;
            p->x = x + 0xE;
            p->y = y;
            p->wh = 0x100030;
            p->clut = 0x786B;
            addPrim24(ot, p);
            p++;
            p->mode = 0xE100025A;
            p->uv = 0xB040;
            p->len = 5;
            p->code = 0x67;
            p->x = x + 0xE;
            p->y = y;
            p->wh = 0x100030;
            p->clut = 0x78AB;
            addPrim24(ot, p);
            p++;
        }
    }

    if (D_800F51E0_gadgets.ammoPanelIn > 0) {
        D_800F51E0_gadgets.ammoPanelX = x - 10;

        if (x < 310) {
            D_800F51E0_gadgets.ammoPanelX = 300;
        }
    } else {
        D_800F51E0_gadgets.ammoPanelX += 10;
        D_800F51E0_gadgets.ammoPanelX += x;

        if (x > 400) {
            D_800F51E0_gadgets.ammoPanelX = 400;
            D_800F51E0_gadgets.ammoPanelIn = 0;
        }
    }

    if (D_800EC392_heldGadget != 3) {
        D_800F527C_ammoPanelIn = -1;
    }

    if (D_800F51E0_gadgets.ammoCycleTimer > 0) {
        D_800F51E0_gadgets.ammoCycleTimer--;
    }

    D_800EC410_game.prim = p;
}
