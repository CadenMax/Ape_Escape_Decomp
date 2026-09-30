#include "ctx.h"
#include "game.h"
#include "tag24.h"

typedef struct {
    s32 score;
    s32 n;
    s16 m;
    s16 flag;
    u8 pad[0x38 - 0xC];
} Player;

typedef struct {
    u32 pad0;
    u32 pad1;
    u32 pad2;
    u32 pad3;
    u8 pad10[0x38 - 0x10];
    Player pl[2];
} Struct8013FC38;

typedef struct {
    u8 tag[3];
    u8 len;
    u32 tpage;
    u8 r, g, b, code;
    s16 x, y;
    u16 uv;
    u16 clut;
    s16 w, h;
} SprtT;

typedef struct {
    u8 pad[0x142];
    u16 unk142;
} Opt;

extern Struct8013FC38 D_8013FC38_players;
extern Game D_800EC410_game;
extern Opt D_800F4410_gameHi;
extern u8 D_8013EB04_strScoreReset[];
extern u8 D_8013EB10_strYes[];
extern u8 D_8013EB14_strNo[];
extern u8 D_8013EB18_str1PVibration[];
extern u8 D_8013EB28_strOn[];
extern u8 D_8013EB2C_strOff[];
extern u8 D_8013EB30_str2PVibration[];
extern u8 D_8013EB40_strStereo[];
extern u8 D_8013EB48_strMono[];
extern u8 D_8013EB50_strReturn[];

extern void Gfx_SwapBuffers_8005DF78(void);
extern void GalaxyMonkey_ReadPads_801360F0(void);
extern void GalaxyMonkey_PollPadState_801364EC(void);
extern void DebugText_Reset_8008C470(void);
extern void GalaxyMonkey_DrawBackground_80137974(void);
extern void Sound_PlaySE_800878D0(s32);
extern void GalaxyMonkey_SetTextPalette_80138390(s32);
extern void GalaxyMonkey_DrawText_801383A8(s32, s32, u8 *, s32);
extern void func_800286EC(s32);
extern void func_8002E540(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void Cd_Manage_800125B8(void);
extern void Sound_SetStereo_80087D3C(u16);
extern void GalaxyMonkey_ResetHighScores_8013609C(void);

static inline void addp(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24(p, t); }
static inline void addpm(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }
static inline void addpmm(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24m(p, t); }
static inline void addpsm(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24(ot, (u32)p << 8); setaddr24m(p, t); }
void GalaxyMonkey_OptionMenu_80136A34(void) {
    s32 sel;
    s32 pad;
    s32 col;
    SprtT *p;
    u8 *s18;

    sel = 0;
    while (1) {
        Gfx_SwapBuffers_8005DF78();
        GalaxyMonkey_ReadPads_801360F0();
        GalaxyMonkey_PollPadState_801364EC();
        pad = (D_8013FC38_players.pad0 & D_8013FC38_players.pad1) | (D_8013FC38_players.pad2 & D_8013FC38_players.pad3);
        DebugText_Reset_8008C470();
        p = D_800EC410_game.prim;
        p->len = 5;
        p->code = 0x65;
        p->x = 0x40;
        p->y = 0x18;
        p->w = 0x100;
        p->h = 0x6E;
        p->tpage = 0xE1000239;
        p->uv = 0;
        p->clut = 0x3A37;
        addpm(D_800EC410_game.ot, p);
        p++;
        D_800EC410_game.prim = p;
        GalaxyMonkey_DrawBackground_80137974();
        s18 = D_8013EB18_str1PVibration;
        if (pad & 0x4000) {
            sel++;
            Sound_PlaySE_800878D0(0);
        }
        if (pad & 0x1000) {
            sel--;
            Sound_PlaySE_800878D0(0);
        }
        if (sel >= 6) {
            sel = (sel % 2) | 0x10;
            GalaxyMonkey_SetTextPalette_80138390(1);
            GalaxyMonkey_DrawText_801383A8(0x7E, 0x9E, D_8013EB04_strScoreReset, 0x808080);
            GalaxyMonkey_SetTextPalette_80138390(0);
            GalaxyMonkey_DrawText_801383A8(0xAE, 0xAC, D_8013EB10_strYes, sel == 0x10 ? 0x808080 : 0x202020);
            GalaxyMonkey_DrawText_801383A8(0xB4, 0xBA, D_8013EB14_strNo, sel == 0x11 ? 0x808080 : 0x202020);
        } else {
            sel = (sel + 5) % 5;
            GalaxyMonkey_SetTextPalette_80138390(0);
            col = 0x202020;
            if (sel == 0) {
                col = 0x808080;
            }
            GalaxyMonkey_DrawText_801383A8(0x66, 0x94, s18, col);
            GalaxyMonkey_DrawText_801383A8(0x10E, 0x94, D_8013FC38_players.pl[0].flag ? D_8013EB28_strOn : D_8013EB2C_strOff, col);
            col = 0x202020;
            if (sel == 1) {
                col = 0x808080;
            }
            GalaxyMonkey_DrawText_801383A8(0x66, 0xA2, D_8013EB30_str2PVibration, col);
            GalaxyMonkey_DrawText_801383A8(0x10E, 0xA2, D_8013FC38_players.pl[1].flag ? D_8013EB28_strOn : D_8013EB2C_strOff, col);
            col = 0x202020;
            if (sel == 2) {
                col = 0x808080;
            }
            GalaxyMonkey_DrawText_801383A8(0x9C, 0xB0, D_800F4410_gameHi.unk142 ? D_8013EB40_strStereo : D_8013EB48_strMono, col);
            GalaxyMonkey_DrawText_801383A8(0x7E, 0xBE, D_8013EB04_strScoreReset, sel == 3 ? 0x808080 : 0x202020);
            {
                s32 c = 0x202020;
                if (sel == 4) {
                    c = 0x808080;
                }
                GalaxyMonkey_DrawText_801383A8(0x9C, 0xCC, D_8013EB50_strReturn, c);
            }
        }
        func_800286EC(0);
        func_8002E540(0);
        func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
        func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        func_80028CE0(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
        Cd_Manage_800125B8();
        switch (sel) {
        case 0:
            if (pad & 0xA060) {
                Sound_PlaySE_800878D0(0);
                D_8013FC38_players.pl[0].flag ^= 1;
            }
            break;
        case 1:
            if (pad & 0xA060) {
                Sound_PlaySE_800878D0(0);
                D_8013FC38_players.pl[1].flag ^= 1;
            }
            break;
        case 2:
            if (pad & 0xA860) {
                D_800F4410_gameHi.unk142 ^= 1;
                Sound_SetStereo_80087D3C(D_800F4410_gameHi.unk142);
                Sound_PlaySE_800878D0(0);
            }
            break;
        case 3:
            if (pad & 0x860) {
                sel = 0x10;
                Sound_PlaySE_800878D0(0);
            }
            break;
        case 4:
            if (pad & 0x860) {
                Sound_PlaySE_800878D0(0xA5);
                return;
            }
            break;
        case 16:
            if (pad & 0x860) {
                sel = 3;
                GalaxyMonkey_ResetHighScores_8013609C();
                Sound_PlaySE_800878D0(0x6C);
            }
            break;
        case 17:
            if (pad & 0x860) {
                Sound_PlaySE_800878D0(0xA5);
                sel = 3;
            }
            break;
        }
    }
}
