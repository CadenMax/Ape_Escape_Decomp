#include "ctx.h"
#include "hud.h"
#include "game.h"
#include "gte_extra.h"
#include "tag24.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    s16 w, h;
} Tile;

typedef struct {
    u8 pad0[0x18];
    CVECTOR c18;
    CVECTOR c1C;
    u8 pad20[0xA];
    u16 fadeTex;                        // LvlHdr.fadeTex: non-zero = build the fade textures; Hud_Draw then calls Room_DrawFadeTextures
} Env;

extern Game D_800EC410_game;
extern s16 D_800E798E_viewMatrixM21;
extern u8 D_800E69C8_camRadarView;
extern HudPanels D_800F4E70_hudPanels;
extern s32 Cutscene_IsActive_8009B880(void);
extern s32 Stage_IsTimed_80097758(void);
extern void Hud_DrawClockIcon_8005FCC4(s32, s32, s32);
extern void Hud_DrawTime_8005F9A8(s32, s32, s32);
extern s32 StageClock_GetFreeze_8005DD64(void);
extern void Hud_DrawFreezeGauge_8005FFF4(s32);
extern void Hud_DrawCookies_8005E4D8(void);
extern void Hud_DrawGadgets_800816F8(void);
extern void Hud_DrawLivesPanel_80095770(void);
extern void Hud_DrawButtonHints_80046BE4(void);
extern void Hud_DrawMonkeyPanel_8009537C(void);
extern void Hud_DrawChipCounter_80095A04(void);
extern void BuzzAttack_DrawMinimap_8013D424(s32);
extern void Room_DrawFadeTextures_8005EAE0(s32);

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24(p, t); }

// Besides the HUD it first draws two full-width background tiles at OT 0xFFF, coloured from the room
// header (c1C above, c18 below a split set by the view matrix).
void Hud_Draw_8005E120(void) {
    Env *env;
    Tile *p;
    s32 a;
    s32 r;
    s32 b;
    s32 k;

    k = D_800EC410_game.transitionReq.b;
    env = D_800EC410_game.roomHeader;

    if (k == 0xB || k == 7 || k == 9) {
        return;
    }

    a = 0x80 - D_800E798E_viewMatrixM21 / 16;
    b = (a < 0) ? 0 : (a >= 0x100 ? 0xFF : a);
    a = b;
    p = D_800EC410_game.prim;
    gte_ldirv(0x1000, 0, 0);
    gte_ldrgb(&env->c1C);
    p->x = 0;
    p->y = 0;
    gte_cc_b();
    p->w = 0x200;
    p->h = a;
    gte_strgb(&p->r);
    p->len = 3;
    p->code = 0x60;
    addp(&D_800EC410_game.ot[0xFFF], p);
    p++;
    gte_ldirv(0x1000, 0, 0);
    gte_ldrgb(&env->c18);
    p->x = 0;
    p->y = a;
    gte_cc_b();
    p->h = 0x100 - a;
    p->w = 0x200;
    gte_strgb(&p->r);
    p->len = 3;
    p->code = 0x60;
    addp(&D_800EC410_game.ot[0xFFF], p);
    p++;
    D_800EC410_game.prim = p;

    if (Cutscene_IsActive_8009B880() != 0) {
        return;
    }

    switch (D_800EC410_game.stage) {
    case 0x1F:
    case 0x20:
        Hud_DrawGadgets_800816F8();
        break;
    default:
        if (D_800E69C8_camRadarView == 1) {
            break;
        }

        if (Stage_IsTimed_80097758() != 0) {
            Hud_DrawClockIcon_8005FCC4(0x90, 0x20, D_800EC410_game.stageClock);
            Hud_DrawTime_8005F9A8(0xA0, 0x20, D_800EC410_game.stageClock);
            r = StageClock_GetFreeze_8005DD64();
            if (r != 0) {
                Hud_DrawFreezeGauge_8005FFF4(r);
            }
        }

        if (D_800F4E70_hudPanels.flags & 0x10) {
            Hud_DrawCookies_8005E4D8();
        }

        if (D_800F4E70_hudPanels.flags & 0x20) {
            Hud_DrawGadgets_800816F8();
        }
        break;
    }

    if (D_800F4E70_hudPanels.flags & 8) {
        Hud_DrawLivesPanel_80095770();
    }

    if ((D_800F4E70_hudPanels.flags & 2) && D_800E69C8_camRadarView != 1) {
        Hud_DrawButtonHints_80046BE4();
    }

    if (D_800F4E70_hudPanels.flags & 4) {
        Hud_DrawMonkeyPanel_8009537C();
    }

    if (D_800F4E70_hudPanels.flags & 1) {
        Hud_DrawChipCounter_80095A04();
    }

    if (D_800EC410_game.stage == 7) {
        BuzzAttack_DrawMinimap_8013D424(0);
    } else if (D_800EC410_game.stage == 0xE) {
        BuzzAttack_DrawMinimap_8013D424(1);
    }

    if (env->fadeTex != 0) {
        Room_DrawFadeTextures_8005EAE0(0);
    }
}
