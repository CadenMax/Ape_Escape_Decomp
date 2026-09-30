#include "ctx.h"
#include "game.h"
#include "player.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u32 mode;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} Spr;

typedef struct {
    s16 x, y;
} Pos;

typedef struct {
    u8 u, v;
    u16 clut;
} Icon;

typedef struct {
    u8 pad[0x88];
    s8 unk88[0xC];
    s16 unk94;
    s16 unk96;
} Unk800F51E0;

extern Game D_800EC410_game;
extern Spr *D_800EC414_gamePrim;
extern Player D_800EC2A0_player;
extern Unk800F51E0 D_800F51E0_gadgets;
extern Pos D_800B2314_hudGadgetPos[];
extern Icon D_800B2334_gadgetIcons[];
extern s32 Player_IsSwimming_80068BDC(void);
extern void Hud_DrawAirGauge_80081214(void);
extern s32 Gadget_CanSwitch_80066FB0(void);
extern void Hud_DrawSlingshotAmmo_8008146C(void);

void Hud_DrawGadgets_800816F8(void) {
    s32 sel = D_800EC2A0_player.heldGadget;
    u32 *ot = (u32 *)((u8 *)&((OtBuf *)D_800EC410_game.db[0].ot)[D_800EC410_game.bufIdx] + 0x4000);
    Spr *p;
    s32 cy;
    s32 cx;
    s32 d;
    s32 i;

    if (Player_IsSwimming_80068BDC() != 0) {
        Hud_DrawAirGauge_80081214();
        return;
    }
    if (Gadget_CanSwitch_80066FB0() == 0) {
        return;
    }
    if (D_800EC2A0_player.heldGadget == 9) {
        return;
    }
    if (D_800EC2A0_player.heldGadget == 3) {
        Hud_DrawSlingshotAmmo_8008146C();
    }
    p = D_800EC410_game.prim;
    cx = 0;
    cy = 0;
    for (i = 0; i < 4; i++) {
        if (D_800F51E0_gadgets.unk88[i] != -1) {
            p->mode = 0xE100021E;
            p->len = 5;
            p->code = 0x65;
            p->clut = D_800B2334_gadgetIcons[D_800F51E0_gadgets.unk88[i]].clut;
            p->x = D_800B2314_hudGadgetPos[i].x - 0x10;
            d = -0x11;
            if (D_800F51E0_gadgets.unk88[i] == sel) {
                d = -0xE;
            }
            p->y = D_800B2314_hudGadgetPos[i].y + d;
            p->w = 0x20;
            p->h = 0x20;
            p->u = D_800B2334_gadgetIcons[D_800F51E0_gadgets.unk88[i]].u;
            p->v = D_800B2334_gadgetIcons[D_800F51E0_gadgets.unk88[i]].v;
            addPrim24(ot, p);
            p++;
        }
        p->mode = 0xE100021D;
        p->code = 0x67;
        p->len = 5;
        p->clut = ((i + 0x1E1) << 6) | 0x37;
        p->x = D_800B2314_hudGadgetPos[i].x - 0x10;
        p->y = D_800B2314_hudGadgetPos[i].y - 0x10;
        p->w = 0x20;
        p->h = 0x20;
        p->v = (i / 2) * 32 + 0x40;
        if (D_800F51E0_gadgets.unk88[i] == sel) {
            p->u = ((i % 2) << 6) + 0x20;
        } else {
            p->u = (i % 2) << 6;
        }
        addPrim24(ot, p);
        p++;
        if (D_800F51E0_gadgets.unk88[i] == sel) {
            cx = D_800B2314_hudGadgetPos[i].x - 0x18;
            cy = D_800B2314_hudGadgetPos[i].y - 0x17;
        }
    }
    if (cx != 0 && cy != 0) {
        cx = (D_800F51E0_gadgets.unk94 + cx) >> 1;
        cy = (D_800F51E0_gadgets.unk96 + cy) >> 1;
        p->len = 5;
        p->mode = 0xE100023D;
        p->code = 0x67;
        p->x = cx;
        p->y = cy;
        D_800F51E0_gadgets.unk94 = cx;
        D_800F51E0_gadgets.unk96 = cy;
        *(u16 *)&p->u = 0x50C0;
        *(u32 *)&p->w = 0x300030;
        p->clut = 0x363F;
        addPrim24(ot, p);
        p++;
    }
    D_800EC414_gamePrim = p;
}
