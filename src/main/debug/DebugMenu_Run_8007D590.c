#include "ctx.h"
#include "game.h"
#include "pad.h"

typedef struct {
    s16 x, y, w, h;
} Rect;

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

typedef struct {
    u8 tag[3], len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} SPR;

typedef struct {
    u16 flags;
    s16 unk2;
    s8 *name;
    void *value;
    s32 (*cb)(s32);
    s32 min;
    s32 max;
    s32 unk18;
    s32 step;
    u8 type;
} Item;

typedef struct {
    s16 x;
    s16 y;
    Item *items;
} Hdr;

typedef struct {
    s16 x;
    s16 y;
    Item *items;
    s16 w;
    s16 h;
    u8 unkC;
    u8 unkD;
    s8 unkE;
    s8 unkF;
    u16 unk10;
    u16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s8 unk1E;
    s8 unk1F;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s32 unk28;
} Win;

extern Game D_800EC410_game;
extern Pad D_800E53E0_pad;
extern Win D_800F5330_debugWindows[];
extern u16 D_800BF020_debugWindowCount;
extern u16 D_800BF022_debugFocusWindow;
extern u16 D_800BF024_debugRepeatTimer;
extern s8 D_800A6194_strFmtColour3SNl[];
extern s8 D_800A619C_strFmtSNl[];
extern s8 D_800A61A0_strFmtS5DNl[];
extern Item D_800B22B0[];
extern s32 D_800F4D10_itemModel2[];
extern s32 D_800E7DC0_projVerts[];

extern void Pad_Update_80013254(s32);
extern void Model_ProjectRigid_800161E0(void *, MATRIX *, s32 *);
extern void Model_Draw_80017CF4(u32 *, s32 *, void *);
extern void Ot_SkipEmptyRuns_8001F3C0(u32 *);
extern void func_800286EC(s32);
extern void func_80028C84(void *);
extern void func_80028CE0(void *);
extern void func_80028D50(void *);
extern void func_80028F1C(void *);
extern void func_80029478(void *, Rect *);
extern void func_8002B3A0(void *, Rect *, s32, s32);
extern void func_8002B430(void *, s32, s32, s32);
extern void func_8002E540(s32);
extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void func_80030E80(MATRIX *, VECTOR *);
extern void Game_Transition_8005D130(s32, s32, s32);
extern void Game_UpdateExit_8005D8C0(void);
extern void Gfx_SwapBuffers_8005DF78(void);
extern s32 DebugMenu_ReadValue_8007D178(void *, s32);
extern void DebugMenu_WriteValue_8007D1E8(void *, s32, s32);
extern s32 DebugMenu_AddWindow_8007D338(Hdr *);
extern void Sound_PlaySE_800878D0(s32);
extern void DebugText_Reset_8008C470(void);
extern void DebugText_SetPos_8008C4A0(s32, s32);
extern void DebugText_Printf_8008C7D0();

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} P_TAG;

#define setaddr(p, _addr) (((P_TAG *) (p))->addr = (u32) (_addr))
#define getaddr(p) ((u32) ((P_TAG *) (p))->addr)
#define addPrim(ot, p) (setaddr(p, getaddr(ot)), setaddr(ot, p))
#define ADDP(K) addPrim(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[K], D_800EC410_game.prim)

#define G4 ((PG4 *) D_800EC410_game.prim)
#define FT4 ((PFT4 *) D_800EC410_game.prim)
#define SP ((SPR *) D_800EC410_game.prim)

// Developer value-editor menu (docs/debug-menus.md). Called every in-game frame
// by Game_InGame; does nothing unless windows were opened
// (D_800BF020_debugWindowCount). Then it runs its own loop until Cross or Select:
// items {flags, name, value, callback, min, max, step, type} are edited with
// the d-pad; flag 0x8003 opens a sub-window, 0x8004 ("RESET") starts exit
// reason 7.
void DebugMenu_Run_8007D590(void) {
    s32 st;
    Win *win;
    Item *it;
    Rect r;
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
    func_8002B3A0(D_800EC410_game.prim, &r, 0, dy);
    func_80028C84(D_800EC410_game.prim);
    D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 0x18;
    while (1) {
        Pad_Update_80013254(0);
        if (D_800E53E0_pad.changed & D_800E53E0_pad.held & 0x140) {
            break;
        }
        if (D_800EC410_game.exitReason.b == 7 || quit) {
            break;
        }
        D_800EC410_game.frame++;
        win = D_800F5330_debugWindows;
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();
        Game_UpdateExit_8005D8C0();
        for (i = 0; i < D_800BF020_debugWindowCount; i++, win++) {
            if (win->unkC == 0) {
                continue;
            }
            win->unk10++;
            win->unk12++;
            if (win->unk12 > 0xFFFD) {
                win->unk12 = 0xFFFE;
            }
            if (win->unkD == 2) {
                s32 y;
                s32 tp;
                s32 cl;
                win->unkD = 1;
                r.x = 0;
                r.y = 0;
                r.w = 0x180;
                r.h = 0x200;
                func_80029478(D_800EC410_game.prim, &r);
                ADDP(0xFFE);
                D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 0xC;
                func_8002B430(D_800EC410_game.prim, 0, 1, 0x1C);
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
                    Rect rs[4] = {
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
            if (win->unk1F == 0 && i != D_800BF022_debugFocusWindow && win->unkD == 0 &&
                win->unk12 >= 0x15) {
                continue;
            }
            if (win->unk12 < 0x15) {
                s32 q;
                s32 a;
                s32 b;
                q = win->unk14 * 96 / win->h;
                a = q - 0x76;
                if (win->x + win->w / 2 + a > 0) {
                    r.x = win->x + win->w / 2 + a;
                    b = q - 0x6A;
                    r.y = cy + (win->y + b);
                    r.w = 0x12;
                    r.h = 0x12;
                    func_8002B3A0(D_800EC410_game.prim, &r, win->x + win->w / 2 + a,
                                  win->y + b + dy);
                    ADDP(0xFF8);
                    D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 0x18;
                }
            }
            win->unk16 = win->unk16 * 9 / 10;
            if (win->unk16 < 2) {
                win->unk16 = 2;
            }
            win->unk14 += win->unk16;
            if (win->h < win->unk14) {
                win->unk14 = win->h;
            }
            if (win->unkD != 0) {
                r.x = win->x;
                r.y = win->y + cy;
                r.w = win->w;
                r.h = win->unk14;
                func_8002B3A0(D_800EC410_game.prim, &r, win->x, win->y + dy);
                ADDP(0xFFA);
                D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 0x18;
                for (j = 0; j < win->unkE; j++) {
                    DebugText_SetPos_8008C4A0(win->x + win->unk18,
                                  win->y + (win->unk1A + j * 10) * win->unk14 / win->h);
                    if (win->items[j].value == 0 && (win->items[j].flags & 0x8000)) {
                        DebugText_Printf_8008C7D0(D_800A6194_strFmtColour3SNl, win->items[j].name);
                    } else {
                        DebugText_Printf_8008C7D0(D_800A619C_strFmtSNl, win->items[j].name);
                    }
                }
            }
            if (win->unk14 == win->h) {
                win->unkD = 0;
            }
            {
            s32 q;
            s32 a;
            s32 b;
            q = win->unk14 * 96 / win->h;
            a = q - 0x76;
            if (win->x + win->w / 2 + a > 0) {
                func_8002B430(D_800EC410_game.prim, 0, 1, 0x1C);
                ADDP(0xFF7);
                D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 8;
                SP->len = 4;
                SP->code = 0x65;
                b = q - 0x6A;
                SP->x0 = win->x + win->w / 2 + a;
                SP->y0 = win->y + b;
                SP->w = 0x12;
                SP->h = 0x12;
                SP->u0 = (win->unk12 < 0x15 && win->unkD == 0) ? (win->unk10 & 3) * 24 : 0;
                SP->v0 = 0xA8;
                SP->clut = 0x7D2C;
                ADDP(0xFF6);
                D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 0x14;
            }
            }
            if (win->unk1F == 0 && (i != D_800BF022_debugFocusWindow || *(u16 *) &win->unkC != 1)) {
                continue;
            }
            r.x = win->x;
            r.y = win->unk24 + cy - 1;
            r.w = win->w;
            r.h = 10;
            func_8002B3A0(D_800EC410_game.prim, &r, win->x, win->unk24 + dy - 1);
            ADDP(0xFF0);
            D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 0x18;
            r.x = win->unk22 - 0xC;
            r.y = win->unk24 + cy - 0xD;
            r.w = 0x18;
            r.h = 0x1A;
            func_8002B3A0(D_800EC410_game.prim, &r, win->unk22 - 0xC, win->unk24 + dy - 0xD);
            ADDP(0xFF0);
            D_800EC410_game.prim = (u8 *)D_800EC410_game.prim + 0x18;
            for (j = 0; j < win->unkE; j++) {
                it = &win->items[j];
                DebugText_SetPos_8008C4A0(win->x + win->unk18, win->y + win->unk1A + j * 10);
                switch (it->flags) {
                case 0xC005:
                case 0xC008:
                    DebugText_Printf_8008C7D0(D_800A61A0_strFmtS5DNl, it->name,
                                  DebugMenu_ReadValue_8007D178(it->value, it->type));
                    break;
                case 0x2006:
                    DebugText_Printf_8008C7D0(D_800A61A0_strFmtS5DNl, it->name, win->unk28);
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
            if (win->unkD == 0) {
                win->unk1F = 0;
            }
            if (win->unkC != 1) {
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
                        if (--win->unkF < 0) {
                            win->unkF += win->unkE;
                        }
                    } while (!(win->items[win->unkF].flags & 0x8000));
                } else if (b & 0x4000) {
                    st = win->unkE;
                    do {
                        if (st < ++win->unkF) {
                            win->unkF = 0;
                        }
                    } while (!(win->items[win->unkF].flags & 0x8000));
                } else if (b & 0xA000) {
                    if (win->items[win->unkF].flags == 0xC005 || win->items[win->unkF].flags == 0xC008) {
                        st = win->items[win->unkF].step;
                        if (b & 8) {
                            st += st * 9;
                        }
                        step = st;
                        if (!(b & 0x2000)) {
                            step = -step;
                        }
                        v = step + DebugMenu_ReadValue_8007D178(win->items[win->unkF].value, win->items[win->unkF].type) / step * step;
                        if (v < win->items[win->unkF].min) {
                            v = win->items[win->unkF].max;
                        } else if (win->items[win->unkF].max < v) {
                            v = win->items[win->unkF].min;
                        }
                        DebugMenu_WriteValue_8007D1E8(win->items[win->unkF].value, v,
                                      win->items[win->unkF].type);
                        if (win->items[win->unkF].flags != 0xC008) {
                            if (win->items[win->unkF].cb(v) == 1) {
                                win->unk1F = 1;
                                win->unkD = 1;
                            }
                        }
                    }
                }
                if (win->unk1E != -1) {
                    D_800F5330_debugWindows[win->unk1E].unk1F = 1;
                    D_800F5330_debugWindows[win->unk1E].unk28 = win->items[win->unkF].unk18;
                }
            }
            {
            MATRIX m;
            SVECTOR sv;
            VECTOR vv;
            Hdr h;
            if (D_800E53E0_pad.changed & D_800E53E0_pad.held & 0x8A0) {
                switch (win->items[win->unkF].flags) {
                case 0x8004:
                    Game_Transition_8005D130(7, D_800EC410_game.room, D_800EC410_game.entrance);
                    Sound_PlaySE_800878D0(3);
                    break;
                case 0x8007:
                case 0xC008:
                    if (win->items[win->unkF].cb != 0) {
                        Item *p = &win->items[win->unkF];
                        if (win->items[win->unkF].cb(DebugMenu_ReadValue_8007D178(p->value, p->type)) == 1) {
                            win->unk1F = 1;
                            win->unkD = 1;
                        }
                        if (!(D_800E53E0_pad.held & 0x80)) {
                            Sound_PlaySE_800878D0(2);
                        }
                    }
                    break;
                case 0x8002:
                case 0x8003:
                    if (win->items[win->unkF].value == 0) {
                        Sound_PlaySE_800878D0(0x24);
                        Sound_PlaySE_800878D0(0x21);
                    } else {
                        s32 n;
                        s32 m;
                        h.x = win->x + win->w + 4;
                        h.y = win->y - 4;
                        h.items = win->items[win->unkF].value;
                        n = DebugMenu_AddWindow_8007D338(&h);
                        if (win->items[win->unkF].flags == 0x8003) {
                            h.x = win->x + 4;
                            h.y = win->y + win->h + 8;
                            h.items = D_800B22B0;
                            D_800F5330_debugWindows[n].unk1E = m = DebugMenu_AddWindow_8007D338(&h);
                            D_800F5330_debugWindows[(s8) m].unk1F = 1;
                            D_800F5330_debugWindows[D_800F5330_debugWindows[n].unk1E].unk28 =
                                D_800F5330_debugWindows[n].items->unk18;
                        }
                        if (win->items[win->unkF].cb != 0) {
                            win->items[win->unkF].cb(0);
                        }
                    }
                    break;
                default:
                    quit = 1;
                    break;
                }
            }
            if (D_800E53E0_pad.changed & D_800E53E0_pad.held & 2) {
                DebugMenu_WriteValue_8007D1E8(win->items[win->unkF].value, win->items[win->unkF].unk18,
                              win->items[win->unkF].type);
            }
            {
                s32 t;
                win->unk22 = win->x + win->unk18 - 0xE;
                win->unk24 = win->y + win->unk1A + win->unkF * 10;
                t = (((win->unk10 + 0x50) >> 1) << 12) / 360;
                t %= 1024;
                sv.vx = t;
                if (sv.vx > 0x200) {
                    sv.vx = 0x400 - t;
                }
                sv.vx = (sv.vx + 0xF00) % 0x1000;
                sv.vy = ((win->unk10 * 3) << 12) / 360 % 0x1000;
                sv.vz = 0;
                func_8002FCE0(&sv, &m);
                m.t[0] = win->unk22 - 0xC0;
                m.t[1] = win->unk24 - 0x7E;
                m.t[2] = 0x180;
                vv.vx = vv.vy = vv.vz = win->unk1C;
                func_80030E80(&m, &vv);
                Model_ProjectRigid_800161E0(D_800F4D10_itemModel2, &m, D_800E7DC0_projVerts);
                Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, D_800F4D10_itemModel2);
            }
            G4->len = 8;
            G4->code = 0x38;
            G4->x0 = win->unk22 + 0xA;
            G4->y0 = win->unk24 - 1;
            G4->x1 = win->unk22 - 0x20 + win->w;
            G4->y1 = win->unk24 - 1;
            G4->x2 = win->unk22 + 0xA;
            G4->y2 = win->unk24 + 9;
            G4->x3 = win->unk22 - 0x20 + win->w;
            G4->y3 = win->unk24 + 9;
            c = (win->unk10 & 0x7F) << 2;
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
        func_800286EC(0);
        func_8002E540(0);
        func_80028D50(&D_800EC410_game.db[idx ^ 1].draw);
        func_80028F1C(&D_800EC410_game.db[idx].disp);
        func_80028CE0(D_800EC410_game.ot + 0xFFF);
    }
    D_800BF020_debugWindowCount = 0;
    D_800BF022_debugFocusWindow = 0;
    D_800EC410_game.debugText = saved;
    Pad_Update_80013254(0);
}
