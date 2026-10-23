// debug_menu.c: the developer value-editor menu (resetting it, reading and writing a bound value, binding
// values, toggles, ranges, callbacks and steps to item rows, opening a window, and DebugMenu_Run, its own
// loop that draws and edits the windows), 0x8007D150-0x8007F460, DebugMenu_Reset .. DebugMenu_Run in address
// order. One of the developers' original files, recovered from the link layout: nop padding opens the text (2
// words after Target_DrawMarkers). Its end leaves no padding in .text (Pause_ResetCheat at 0x8007F460 starts
// on a 16-byte boundary by chance) and comes from the data: its rodata (the format strings from
// D_800A6194_strFmtColour3SNl) ends in 8 bytes of padding before the pause file's 16-aligned jump table
// jtbl_800A61B0, and its data (D_800B22B0_linkedWindowItems) ends in 72 bytes of padding before the pause
// file's 16-aligned D_800B2300_cheatCodes (build/tu-map/main.tsv rates the row "medium" for that reason). The
// file name is ours, from the DebugMenu_ prefix; no string names it. One setting builds the whole file: GCC
// 2.8.1 -O2 -G0 -mhard-float (the loop-invariant hoisting pin) with GNU as (tools/compiler_assignments.json).
#include "ctx.h"
#include "game.h"
#include "pad.h"

#define setaddr(p, _addr) (((P_TAG *) (p))->addr = (u32) (_addr))
#define getaddr(p) ((u32) ((P_TAG *) (p))->addr)
#define addPrim(ot, p) (setaddr(p, getaddr(ot)), setaddr(ot, p))
#define ADDP(K) addPrim(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[K], D_800EC410_game.prim)
#define G4 ((PG4 *) D_800EC410_game.prim)
#define FT4 ((PFT4 *) D_800EC410_game.prim)
#define SP ((SPR *) D_800EC410_game.prim)

// A POLY_G4 primitive.
typedef struct {
    u8 tag[3], len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
} PG4;

// A POLY_FT4 primitive.
typedef struct {
    u8 tag[3], len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} PFT4;

// A SPRT primitive.
typedef struct {
    u8 tag[3], len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} SPR;

// A developer-menu item row (0x24 bytes): {flags, name, value, callback, min, max, initValue, step, type}.
typedef struct {
    u16 flags;
    s16 unk2;
    u8 *name;
    void *value;
    s32 (*cb)(s32);
    s32 min;
    s32 max;
    s32 initValue;                      // value read when the item was bound; R2 writes it back
    s32 step;
    u8 type;
} Item;

// A window as DebugMenu_AddWindow_8007D338 takes it: position and item rows.
typedef struct {
    s16 x;                              // window x
    s16 y;                              // window y
    Item *items;                        // item array (0x24-byte rows, flags 0 ends)
} MenuWindowDef;

// An open developer-menu window, D_800F5330_debugWindows[6].
typedef struct {
    s16 x;
    s16 y;
    Item *items;
    s16 w;
    s16 h;
    u8 mode;                            // 0 skipped, 1 has a selectable row and takes input, 2 no selectable row (display only)
    u8 drawState;                       // 2 = draw the background and border next pass, then 1; while nonzero the window rect (openH rows) is copied in VRAM from the drawing area to the display area (SetDrawMove) and the row names redrawn; 0 once openH reaches h; an item callback returning 1 sets it back to 1
    s8 itemCount;                       // rows up to the 0-flag terminator
    s8 cursor;                          // selected row index, -1 if none is selectable
    u16 frame;                          // counts up every pass, drives the animations
    u16 age;                            // frames since the window was added, saturates at 0xFFFE; while < 0x15 the window is drawn even when unfocused and the corner sprite animates
    s16 openH;                          // height revealed so far; grows by openSpeed up to h
    s16 openSpeed;                      // opening step: starts h/4 (min 16), decays *9/10 to min 2
    s16 textX;                          // row text x offset from the window x (0x11, +0x12 when a row is selectable)
    s16 textY;                          // first row y offset from the window y (0xF); rows are 10 px apart
    s16 cursorScale;                    // ScaleMatrix scale of the cursor model (0x5C2)
    s8 linkedWindow;                    // index of the extra window opened over D_800B22B0_linkedWindowItems (one 0x2006 row) for a 0x8003 sub-window, -1 = none; when opened it gets redraw = 1 and shownValue = items[0].initValue, on each d-pad repeat tick redraw = 1 and shownValue = items[cursor].initValue
    s8 redraw;                          // 1 = draw the rows this pass even when the window is not focused; cleared after a pass with drawState 0
    s16 unk20;
    s16 cursorX;                        // screen x of the cursor model
    s16 cursorY;                        // screen y of the cursor row
    s16 unk26;
    s32 shownValue;                     // the number a 0x2006 row prints; copied from items[0].initValue (on open) or items[cursor].initValue (d-pad repeat) of the window whose linkedWindow is this one
} Win;

// An ordering-table entry (or a primitive's tag word): the next pointer's low 24 bits and a length.
typedef struct {
    u32 addr : 24;
    u32 len : 8;
} P_TAG;

extern u16 D_800BF020_debugWindowCount;
extern u16 D_800BF022_debugFocusWindow;
extern u16 D_800BF024_debugRepeatTimer;
extern Win D_800F5330_debugWindows[];
extern Game D_800EC410_game;
extern Pad D_800E53E0_pad;
extern s8 D_800A6194_strFmtColour3SNl[];
extern s8 D_800A619C_strFmtSNl[];
extern s8 D_800A61A0_strFmtS5DNl[];
extern Item D_800B22B0_linkedWindowItems[];
extern s32 D_800F4D10_itemModel2[];
extern s32 D_800E7DC0_projVerts[];

extern void Pad_Update_80013254(s32);
extern void Model_ProjectRigid_800161E0(void *, MATRIX *, s32 *);
extern void Model_Draw_80017CF4(u32 *, s32 *, void *);
extern void Ot_SkipEmptyRuns_8001F3C0(u32 *);
extern void DrawSync(s32);
extern void DrawPrim(void *);
extern void DrawOTag(void *);
extern void PutDrawEnv(void *);
extern void PutDispEnv(void *);
extern void SetDrawArea(void *, PsxRect *);
extern void SetDrawMove(void *, PsxRect *, s32, s32);
extern void SetDrawTPage(void *, s32, s32, s32);
extern void VSync(s32);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern void ScaleMatrix(MATRIX *, VECTOR *);
extern void Game_Transition_8005D130(s32, s32, s32);
extern void Game_UpdateExit_8005D8C0(void);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void Sound_PlaySE_800878D0(s32);
extern void DebugText_Reset_8008C470(void);
extern void DebugText_SetPos_8008C4A0(s32, s32);
extern void DebugText_Printf_8008C7D0();

// ---- Values and items ----------------------------------------------------

void DebugMenu_Reset_8007D150(void) {
    D_800BF020_debugWindowCount = 0;
    D_800BF022_debugFocusWindow = 0;
    D_800BF024_debugRepeatTimer = 1;
}

// DebugMenu_NoCallback_8007D170 - verified byte-identical
void DebugMenu_NoCallback_8007D170(void) {
}

// The caller supplies one of the four supported scalar types.
s32 DebugMenu_ReadValue_8007D178(void *ptr, s32 type) {
    switch (type) {
    case 0:
        return *(s8 *)ptr;
    case 1:
        return *(s16 *)ptr;
    case 2:
        return *(s32 *)ptr;
    case 3:
        return *(u8 *)ptr;
    }
}

void DebugMenu_WriteValue_8007D1E8(void *addr, s32 value, s32 type) {
    switch (type) {
    case 0:
        *(u8 *)addr = value;
        break;
    case 1:
        *(s16 *)addr = value;
        break;
    case 2:
        *(s32 *)addr = value;
        break;
    case 3:
        *(u8 *)addr = value;
        break;
    }
}

void DebugMenu_BindValue_8007D240(Item *item, s32 addr, s32 type) {
    item->type = type;
    item->cb = (s32 (*)(s32))&DebugMenu_NoCallback_8007D170;
    item->value = (void *)addr;
    item->initValue = DebugMenu_ReadValue_8007D178((void *)addr, type);
    item->min = -0x270F;
    item->max = 0x270F;
    item->step = 1;
}

void DebugMenu_BindToggle_8007D29C(Item *item, s32 addr, s32 type) {
    item->type = type;
    item->cb = (s32 (*)(s32))&DebugMenu_NoCallback_8007D170;
    item->value = (void *)addr;
    item->initValue = DebugMenu_ReadValue_8007D178((void *)addr, type);
    item->step = 1;
    item->min = 0;
    item->max = 1;
}

// DebugMenu_SetRange_8007D2F0 - verified byte-identical
void DebugMenu_SetRange_8007D2F0(int *a0, int a1, int a2) {
    a0[4] = a1;
    a0[5] = a2;
}

// DebugMenu_SetCallback_8007D2FC - verified byte-identical
void DebugMenu_SetCallback_8007D2FC(void *a0, int a1)
{
    *(int *)((char *)a0 + 0xC) = a1;
}

// DebugMenu_SetStep_8007D304 - verified byte-identical
void DebugMenu_SetStep_8007D304(int *item, int step) {
    item[7] = step;
}

// DebugMenu_TextLen_8007D30C - verified byte-identical
// Returns length + 1 (p ends one past the NUL); a leading 0x60 code is not counted (its 2 bytes are skipped).
int DebugMenu_TextLen_8007D30C(unsigned char *str) {
    unsigned char *p = str;

    if (*str == 0x60) {
        str += 2;
    }
    while (*p++ != 0) {}
    return p - str;
}

// ---- Windows and the menu loop -------------------------------------------

// Opens a debug-menu window {x, y, items} and returns its index (-1 when 6 windows are already open).
s32 DebugMenu_AddWindow_8007D338(MenuWindowDef *def) {
    Win *win;
    Item *item;
    s32 max;
    s32 w;
    s16 h;
    s32 q;

    item = def->items;
    max = 0;

    if (D_800BF020_debugWindowCount >= 6) {
        return -1;
    }

    win = &D_800F5330_debugWindows[D_800BF020_debugWindowCount];
    *(MenuWindowDef *)win = *def;
    win->mode = 1;
    win->drawState = 2;
    win->textX = 0x11;
    win->textY = 0xF;
    win->linkedWindow = -1;
    win->cursor = -1;
    win->age = 0;
    win->frame = 0;
    win->redraw = 0;
    win->cursorScale = 0x5C2;
    win->itemCount = 0;

    while (item->flags != 0) {
        w = DebugMenu_TextLen_8007D30C(item->name);

        if (item->flags & 0x6000) {
            w += 5;
        }

        if (max < w) {
            max = w;
        }

        if (win->cursor == -1 && (item->flags & 0x8000)) {
            win->cursor = win->itemCount;
        }

        item++;
        win->itemCount++;
    }

    if (win->cursor == -1) {
        win->mode = 2;
    } else {
        win->textX += 0x12;
        D_800BF022_debugFocusWindow = D_800BF020_debugWindowCount;
    }

    win->cursorX = win->x + win->textX;
    win->cursorY = win->y + win->textY;
    win->w = win->textX + (max + 1) * 8;
    h = (win->textY + win->itemCount * 5) * 2 - 5;
    win->h = h;
    if (win->y + h >= 0xF0) {
        win->y -= (win->y + h) - 0xE8;
    }

    win->openH = 0;
    q = win->h / 4;
    win->openSpeed = q;

    if (q < 0x10) {
        win->openSpeed = 0x10;
    }

    D_800BF020_debugWindowCount++;
    return D_800BF020_debugWindowCount - 1;
}

// Developer value-editor menu (docs/debug-menus.md). Called on every non-exit frame
// (transitionReq != 6) by Game_InGame; does nothing unless windows were opened
// (D_800BF020_debugWindowCount). Then it runs its own loop until Cross or Select,
// a transition 7 request, or a confirm on a row with no action:
// items {flags, name, value, callback, min, max, initValue, step, type} are edited with
// the d-pad; flags 0x8002 / 0x8003 open a sub-window (0x8003 also a value window),
// 0x8004 ("RESET") starts exit reason 7.
void DebugMenu_Run_8007D590(void) {
    s32 st;
    Win *win;
    Item *it;
    PsxRect r;
    s32 i;
    s32 j;
    s32 k;
    s32 v;
    u32 q;
    u32 c;
    u32 d;
    s32 step;
    s16 cy;
    s16 dy;
    s32 idx;
    u16 saved;
    s32 quit;

    quit = 0;

    if (D_800BF020_debugWindowCount == 0) {
        return;
    }

    saved = D_800EC410_game.debugText;
    idx = D_800EC410_game.bufIdx;
    D_800EC410_game.debugText = 1;
    dy = D_800EC410_game.db[idx].disp.disp.y;
    cy = D_800EC410_game.db[idx].draw.clip.y;
    r.x = 0;
    r.y = cy;
    r.w = 0x17F;
    r.h = 0xFF;
    SetDrawMove(D_800EC410_game.prim, &r, 0, dy);
    DrawPrim(D_800EC410_game.prim);
    D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 0x18;

    while (1) {
        Pad_Update_80013254(0);

        if (D_800E53E0_pad.changed & D_800E53E0_pad.held & 0x140) {
            break;
        }

        if (D_800EC410_game.transitionReq.b == 7 || quit) {
            break;
        }

        D_800EC410_game.frame++;
        win = D_800F5330_debugWindows;
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();
        Game_UpdateExit_8005D8C0();

        for (i = 0; i < D_800BF020_debugWindowCount; i++, win++) {
            if (win->mode == 0) {
                continue;
            }

            win->frame++;
            win->age++;
            if (win->age > 0xFFFD) {
                win->age = 0xFFFE;
            }

            if (win->drawState == 2) {
                s32 y;
                s32 tp;
                s32 cl;
                win->drawState = 1;
                r.x = 0;
                r.y = 0;
                r.w = 0x180;
                r.h = 0x200;
                SetDrawArea(D_800EC410_game.prim, &r);
                ADDP(0xFFE);
                D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 0xC;
                SetDrawTPage(D_800EC410_game.prim, 0, 1, 0x1C);
                ADDP(0xFFD);
                D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 8;
                y = win->y + (cy == D_800EC410_game.db[1].draw.clip.y ? 0x100 : -0x100);
                tp = 0x5C;
                G4->len = 8;
                G4->code = 0x3B;
                G4->x0 = win->x;
                G4->y0 = y;
                G4->x1 = win->x + win->w;
                G4->y1 = y;
                G4->x2 = win->x;
                G4->y2 = win->h + y;
                G4->x3 = win->x + win->w;
                G4->y3 = win->h + y;
                G4->r0 = 0;
                G4->g0 = 0xF0;
                G4->b0 = 0xDC;
                G4->r1 = 0;
                G4->g1 = 0x3E;
                G4->b1 = 0x2D;
                G4->r2 = 0;
                G4->g2 = 0x2D;
                G4->b2 = 0x5F;
                G4->r3 = 0;
                G4->g3 = 0xA;
                G4->b3 = 0x28;
                ADDP(0xFFC);
                D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 0x24;
                {
                    PsxRect rs[4] = {
                        { win->x, y, 7, win->h },
                        { win->x + win->w - 1, win->h + y, -7, ~win->h },
                        { win->x, y, win->w, 5 },
                        { win->x + win->w, win->h + y, -win->w, -6 },
                    };

                    cl = 0x7F2C;

                    for (k = 0; k < 2; k++) {
                        G4->len = 8;
                        G4->code = 0x3B;
                        G4->x0 = win->x + k * (win->w - 7);
                        G4->y0 = y + 5;
                        G4->x1 = win->x + k * (win->w - 7) + 7;
                        G4->y1 = y + 5;
                        G4->x2 = win->x + k * (win->w - 7);
                        G4->y2 = y + 0x11 - k * 4;
                        G4->x3 = win->x + k * (win->w - 7) + 7;
                        G4->y3 = y + 0x11 - k * 4;
                        G4->r0 = 0x4C;
                        G4->g0 = 0x4C;
                        G4->b0 = 0x42;
                        G4->r1 = 0x42;
                        G4->g1 = 0x42;
                        G4->b1 = 0x38;
                        G4->r2 = 0x10;
                        G4->g2 = 0x10;
                        G4->b2 = 6;
                        G4->r3 = 0;
                        G4->g3 = 0;
                        G4->b3 = 0;
                        ADDP(0xFFB);
                        D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 0x24;
                    }

                    for (k = 3; k >= 0; k--) {
                        FT4->len = 9;
                        FT4->code = 0x2D;
                        FT4->x0 = rs[k].x;
                        FT4->y0 = rs[k].y;
                        FT4->x1 = rs[k].x + rs[k].w;
                        FT4->y1 = rs[k].y;
                        FT4->x2 = rs[k].x;
                        FT4->y2 = rs[k].y + rs[k].h;
                        FT4->x3 = rs[k].x + rs[k].w;
                        FT4->y3 = rs[k].y + rs[k].h;

                        if (k < 2) {
                            FT4->u0 = 0xF0;
                            FT4->v0 = 0x88;
                            FT4->u1 = 0xF8;
                            FT4->v1 = 0x88;
                            FT4->u2 = 0xF0;
                            FT4->v2 = 0xC8;
                            FT4->u3 = 0xF8;
                            FT4->v3 = 0xC8;
                        } else {
                            FT4->u0 = 0xB8;
                            FT4->v0 = 0x80;
                            FT4->u1 = 0xF8;
                            FT4->v1 = 0x80;
                            FT4->u2 = 0xB8;
                            FT4->v2 = 0x88;
                            FT4->u3 = 0xF8;
                            FT4->v3 = 0x88;
                        }

                        ADDP(0xFFB);
                        FT4->tpage = tp;
                        FT4->clut = cl;
                        D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 0x28;
                    }
                }
            }

            if (win->redraw == 0 && i != D_800BF022_debugFocusWindow && win->drawState == 0 &&
                win->age >= 0x15) {
                continue;
            }

            if (win->age < 0x15) {
                s32 q;
                s32 a;
                s32 b;
                q = win->openH * 96 / win->h;
                a = q - 0x76;
                if (win->x + win->w / 2 + a > 0) {
                    r.x = win->x + win->w / 2 + a;
                    b = q - 0x6A;
                    r.y = cy + (win->y + b);
                    r.w = 0x12;
                    r.h = 0x12;
                    SetDrawMove(D_800EC410_game.prim, &r, win->x + win->w / 2 + a,
                                  win->y + b + dy);
                    ADDP(0xFF8);
                    D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 0x18;
                }
            }

            win->openSpeed = win->openSpeed * 9 / 10;
            if (win->openSpeed < 2) {
                win->openSpeed = 2;
            }

            win->openH += win->openSpeed;
            if (win->h < win->openH) {
                win->openH = win->h;
            }

            if (win->drawState != 0) {
                r.x = win->x;
                r.y = win->y + cy;
                r.w = win->w;
                r.h = win->openH;
                SetDrawMove(D_800EC410_game.prim, &r, win->x, win->y + dy);
                ADDP(0xFFA);
                D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 0x18;

                for (j = 0; j < win->itemCount; j++) {
                    DebugText_SetPos_8008C4A0(win->x + win->textX,
                                  win->y + (win->textY + j * 10) * win->openH / win->h);

                    if (win->items[j].value == 0 && (win->items[j].flags & 0x8000)) {
                        DebugText_Printf_8008C7D0(D_800A6194_strFmtColour3SNl, win->items[j].name);
                    } else {
                        DebugText_Printf_8008C7D0(D_800A619C_strFmtSNl, win->items[j].name);
                    }
                }
            }

            if (win->openH == win->h) {
                win->drawState = 0;
            }

            {
            s32 q;
            s32 a;
            s32 b;
            q = win->openH * 96 / win->h;
            a = q - 0x76;
            if (win->x + win->w / 2 + a > 0) {
                SetDrawTPage(D_800EC410_game.prim, 0, 1, 0x1C);
                ADDP(0xFF7);
                D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 8;
                SP->len = 4;
                SP->code = 0x65;
                b = q - 0x6A;
                SP->x0 = win->x + win->w / 2 + a;
                SP->y0 = win->y + b;
                SP->w = 0x12;
                SP->h = 0x12;
                SP->u0 = (win->age < 0x15 && win->drawState == 0) ? (win->frame & 3) * 24 : 0;
                SP->v0 = 0xA8;
                SP->clut = 0x7D2C;
                ADDP(0xFF6);
                D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 0x14;
            }
            }

            if (win->redraw == 0 && (i != D_800BF022_debugFocusWindow || *(u16 *) &win->mode != 1)) {
                continue;
            }

            r.x = win->x;
            r.y = win->cursorY + cy - 1;
            r.w = win->w;
            r.h = 10;
            SetDrawMove(D_800EC410_game.prim, &r, win->x, win->cursorY + dy - 1);
            ADDP(0xFF0);
            D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 0x18;
            r.x = win->cursorX - 0xC;
            r.y = win->cursorY + cy - 0xD;
            r.w = 0x18;
            r.h = 0x1A;
            SetDrawMove(D_800EC410_game.prim, &r, win->cursorX - 0xC, win->cursorY + dy - 0xD);
            ADDP(0xFF0);
            D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 0x18;

            for (j = 0; j < win->itemCount; j++) {
                it = &win->items[j];
                DebugText_SetPos_8008C4A0(win->x + win->textX, win->y + win->textY + j * 10);

                switch (it->flags) {
                case 0xC005:
                case 0xC008:
                    DebugText_Printf_8008C7D0(D_800A61A0_strFmtS5DNl, it->name,
                                  DebugMenu_ReadValue_8007D178(it->value, it->type));
                    break;
                case 0x2006:
                    DebugText_Printf_8008C7D0(D_800A61A0_strFmtS5DNl, it->name, win->shownValue);
                    break;
                default:
                    if (it->value == 0 && (it->flags & 0x8000)) {
                        DebugText_Printf_8008C7D0(D_800A6194_strFmtColour3SNl, it->name);
                    } else {
                        DebugText_Printf_8008C7D0(D_800A619C_strFmtSNl, it->name);
                    }
                    break;
                }
            }

            if (win->drawState == 0) {
                win->redraw = 0;
            }

            if (win->mode != 1) {
                continue;
            }

            if (!(D_800E53E0_pad.held & 0xF000)) {
                D_800BF024_debugRepeatTimer = 1;
            } else if (--D_800BF024_debugRepeatTimer == 0) {
                u32 b;
                Sound_PlaySE_800878D0(1);

                if (!(D_800E53E0_pad.changed & D_800E53E0_pad.held)) {
                    D_800BF024_debugRepeatTimer = 3;
                } else {
                    D_800BF024_debugRepeatTimer = 0x14;
                }

                b = D_800E53E0_pad.held;
                if (b & 0x1000) {
                    do {
                        if (--win->cursor < 0) {
                            win->cursor += win->itemCount;
                        }
                    } while (!(win->items[win->cursor].flags & 0x8000));
                } else if (b & 0x4000) {
                    st = win->itemCount;
                    do {
                        if (st < ++win->cursor) {
                            win->cursor = 0;
                        }
                    } while (!(win->items[win->cursor].flags & 0x8000));
                } else if (b & 0xA000) {
                    if (win->items[win->cursor].flags == 0xC005 || win->items[win->cursor].flags == 0xC008) {
                        st = win->items[win->cursor].step;

                        if (b & 8) {
                            st += st * 9;
                        }

                        step = st;

                        if (!(b & 0x2000)) {
                            step = -step;
                        }

                        v = step + DebugMenu_ReadValue_8007D178(win->items[win->cursor].value, win->items[win->cursor].type) / step * step;
                        if (v < win->items[win->cursor].min) {
                            v = win->items[win->cursor].max;
                        } else if (win->items[win->cursor].max < v) {
                            v = win->items[win->cursor].min;
                        }

                        DebugMenu_WriteValue_8007D1E8(win->items[win->cursor].value, v,
                                      win->items[win->cursor].type);

                        if (win->items[win->cursor].flags != 0xC008) {
                            if (win->items[win->cursor].cb(v) == 1) {
                                win->redraw = 1;
                                win->drawState = 1;
                            }
                        }
                    }
                }

                if (win->linkedWindow != -1) {
                    D_800F5330_debugWindows[win->linkedWindow].redraw = 1;
                    D_800F5330_debugWindows[win->linkedWindow].shownValue = win->items[win->cursor].initValue;
                }
            }

            {
            MATRIX m;
            SVECTOR sv;
            VECTOR vv;
            MenuWindowDef h;

            if (D_800E53E0_pad.changed & D_800E53E0_pad.held & 0x8A0) {
                switch (win->items[win->cursor].flags) {
                case 0x8004:
                    Game_Transition_8005D130(7, D_800EC410_game.room, D_800EC410_game.entrance);
                    Sound_PlaySE_800878D0(3);
                    break;
                case 0x8007:
                case 0xC008:
                    if (win->items[win->cursor].cb != 0) {
                        Item *p = &win->items[win->cursor];
                        if (win->items[win->cursor].cb(DebugMenu_ReadValue_8007D178(p->value, p->type)) == 1) {
                            win->redraw = 1;
                            win->drawState = 1;
                        }

                        if (!(D_800E53E0_pad.held & 0x80)) {
                            Sound_PlaySE_800878D0(2);
                        }
                    }
                    break;
                case 0x8002:
                case 0x8003:
                    if (win->items[win->cursor].value == 0) {
                        Sound_PlaySE_800878D0(0x24);
                        Sound_PlaySE_800878D0(0x21);
                    } else {
                        s32 n;
                        s32 m;
                        h.x = win->x + win->w + 4;
                        h.y = win->y - 4;
                        h.items = win->items[win->cursor].value;
                        n = DebugMenu_AddWindow_8007D338(&h);

                        if (win->items[win->cursor].flags == 0x8003) {
                            h.x = win->x + 4;
                            h.y = win->y + win->h + 8;
                            h.items = D_800B22B0_linkedWindowItems;
                            D_800F5330_debugWindows[n].linkedWindow = m = DebugMenu_AddWindow_8007D338(&h);
                            D_800F5330_debugWindows[(s8) m].redraw = 1;
                            D_800F5330_debugWindows[D_800F5330_debugWindows[n].linkedWindow].shownValue =
                                D_800F5330_debugWindows[n].items->initValue;
                        }

                        if (win->items[win->cursor].cb != 0) {
                            win->items[win->cursor].cb(0);
                        }
                    }
                    break;
                default:
                    quit = 1;
                    break;
                }
            }

            if (D_800E53E0_pad.changed & D_800E53E0_pad.held & 2) {
                DebugMenu_WriteValue_8007D1E8(win->items[win->cursor].value, win->items[win->cursor].initValue,
                              win->items[win->cursor].type);
            }

            {
                s32 t;
                win->cursorX = win->x + win->textX - 0xE;
                win->cursorY = win->y + win->textY + win->cursor * 10;
                t = (((win->frame + 0x50) >> 1) << 12) / 360;
                t %= 1024;
                sv.vx = t;
                if (sv.vx > 0x200) {
                    sv.vx = 0x400 - t;
                }

                sv.vx = (sv.vx + 0xF00) % 0x1000;
                sv.vy = ((win->frame * 3) << 12) / 360 % 0x1000;
                sv.vz = 0;
                RotMatrixZYX(&sv, &m);
                m.t[0] = win->cursorX - 0xC0;
                m.t[1] = win->cursorY - 0x7E;
                m.t[2] = 0x180;
                vv.vx = vv.vy = vv.vz = win->cursorScale;
                ScaleMatrix(&m, &vv);
                Model_ProjectRigid_800161E0(D_800F4D10_itemModel2, &m, D_800E7DC0_projVerts);
                Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, D_800F4D10_itemModel2);
            }

            G4->len = 8;
            G4->code = 0x38;
            G4->x0 = win->cursorX + 0xA;
            G4->y0 = win->cursorY - 1;
            G4->x1 = win->cursorX - 0x20 + win->w;
            G4->y1 = win->cursorY - 1;
            G4->x2 = win->cursorX + 0xA;
            G4->y2 = win->cursorY + 9;
            G4->x3 = win->cursorX - 0x20 + win->w;
            G4->y3 = win->cursorY + 9;
            c = (win->frame & 0x7F) << 2;
            if (c >= 0x100) {
                c = 0x1FF - c;
            }

            d = c ^ 0xFF;
            q = (c << 16) | (d << 8);
            *(u32 *) &G4->r0 = q | 0x39000000;
            *(u32 *) &G4->r1 = c | (d << 16);
            *(u32 *) &G4->r2 = (c << 8) | d;
            *(u32 *) &G4->r3 = q;
            ADDP(0xFEF);
            D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 0x24;
            }
        }

        Ot_SkipEmptyRuns_8001F3C0(D_800EC410_game.db[D_800EC410_game.bufIdx].ot);
        DrawSync(0);
        VSync(0);
        PutDrawEnv(&D_800EC410_game.db[idx ^ 1].draw);
        PutDispEnv(&D_800EC410_game.db[idx].disp);
        DrawOTag(D_800EC410_game.ot + 0xFFF);
    }

    D_800BF020_debugWindowCount = 0;
    D_800BF022_debugFocusWindow = 0;
    D_800EC410_game.debugText = saved;
    Pad_Update_80013254(0);
}

