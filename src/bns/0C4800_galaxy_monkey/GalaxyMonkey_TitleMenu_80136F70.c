#include "ctx.h"
#include "galaxymonkey.h"
#include "game.h"
#include "tag24.h"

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
    u8 pad0[0x74];
} Obj2;

extern GalaxyPlayers D_8013FC38_players;
extern Game D_800EC410_game;
extern GalaxyPlayState D_8013F420_playState;
extern s32 D_8013F020_bgScroll;
extern SVECTOR D_800F4BF0_boneAngles[];
extern GalaxyBody D_8013FDB0_ships[2];
extern Obj2 D_8013FE10_shipDir[];
extern MATRIX D_800E7980_viewMatrix;
extern MATRIX D_800AF180_aspectMatrix;
extern s32 D_800E7DC0_projVerts;
extern u8 D_8013EBA0_strNormalPlay[];
extern u8 D_8013EBAC_strTimeAttack[];
extern u8 D_8013EBC4_strHowTo[];
extern u8 D_8013EBCC_strOption[];
extern u8 D_8013EBD4_strExit[];
extern u8 D_8013EBDC_strExitQ[];
extern u8 D_8013EB10_strYes[];
extern u8 D_8013EB14_strNo[];

extern void GalaxyMonkey_ResetPlayer_8013AE5C(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void GalaxyMonkey_ReadPads_801360F0(void);
extern void GalaxyMonkey_PollPadState_801364EC(void);
extern void DebugText_Reset_8008C470(void);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void GalaxyMonkey_DrawBackground_80137974(void);
extern s32 func_8002FB70(s32);
extern void Matrix_FromDirXZ_80014824(void *, s32);
extern void Model_BuildBoneMats_80015524(GalaxyBody *, s32);
extern void Model_ProjectVerts_80016A80(GalaxyBody *);
extern void Model_Draw_80017CF4(void *, s32 *, GalaxyBody *);
extern void Sound_PlaySE_800878D0(s32);
extern void GalaxyMonkey_SetTextPalette_80138390(s32);
extern void GalaxyMonkey_DrawText_801383A8(s32, s32, u8 *, s32);
extern void func_800286EC(s32);
extern void func_8002E540(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void Cd_Manage_800125B8(void);
extern void GalaxyMonkey_OptionMenu_80136A34(void);
extern void GalaxyMonkey_SaveHighScores_801360C8(void);

static inline void addpm(u32 *ot, void *p) { u32 t = getaddr24(ot); setaddr24m(ot, (u32)p << 8); setaddr24(p, t); }

// Return value drives Main: 0 = a player joined (join screen, then play), 1 = HOW TO or 600 idle frames (how-to / attract loop), -1 = EXIT (back to the Time Station, mode 0xD).
s32 GalaxyMonkey_TitleMenu_80136F70(void) {
    s32 sel;
    s32 idle;
    s32 pad;
    s32 i;
    s32 t;
    GalaxyBody *o;
    Obj2 *o2;
    SprtT *p;

    sel = 0;
    idle = 0;
    GalaxyMonkey_ResetPlayer_8013AE5C(0);
    GalaxyMonkey_ResetPlayer_8013AE5C(1);
    do {
        Gfx_SwapBuffers_8005DF78();
        GalaxyMonkey_ReadPads_801360F0();
        GalaxyMonkey_PollPadState_801364EC();
        pad = (D_8013FC38_players.held1 & D_8013FC38_players.changed1) | (D_8013FC38_players.held2 & D_8013FC38_players.changed2);
        if (pad) {
            idle = 0;
        } else {
            idle++;
        }
        D_800EC410_game.frame++;
        DebugText_Reset_8008C470();
        Matrix_Identity_8004639C(&D_800E7980_viewMatrix);
        func_8002FF70(&D_800AF180_aspectMatrix, &D_800E7980_viewMatrix, &D_800E7980_viewMatrix);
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
        D_8013F020_bgScroll = 0;
        GalaxyMonkey_DrawBackground_80137974();
        for (i = 0; i < 1; i++) {
            D_8013FDB0_ships[i].posX = func_8002FB70(D_800EC410_game.frame * 13) >> 3;
            t = func_8002FB70(D_800EC410_game.frame * 12);
            D_8013FDB0_ships[i].posY = t * func_8002FB70(D_800EC410_game.frame << 5) >> 15;
            D_8013FDB0_ships[i].posZ = (func_8002FB70(D_800EC410_game.frame * 11) >> 4) + 0x3D8;
            D_8013FDB0_ships[i].dir.vx = 0;
            D_8013FDB0_ships[i].dir.vy = 0;
            D_8013FDB0_ships[i].dir.vz = -0x1000;
            Matrix_FromDirXZ_80014824(&D_8013FE10_shipDir[i], (s32)D_8013FDB0_ships[i].boneMats);
            D_800F4BF0_boneAngles[0].vx = 0;
            D_800F4BF0_boneAngles[0].vy = D_800EC410_game.frame * 8;
            D_800F4BF0_boneAngles[0].vz = 0;
            D_800F4BF0_boneAngles[1].vx = 0;
            D_800F4BF0_boneAngles[1].vy = D_800EC410_game.frame * 32;
            D_800F4BF0_boneAngles[1].vz = 0;
            D_800F4BF0_boneAngles[2].vx = 0;
            D_800F4BF0_boneAngles[2].vy = -D_800EC410_game.frame * 64;
            D_800F4BF0_boneAngles[2].vz = 0;
            Model_BuildBoneMats_80015524(&D_8013FDB0_ships[i], 1);
            Model_ProjectVerts_80016A80(&D_8013FDB0_ships[i]);
            Model_Draw_80017CF4(D_800EC410_game.ot, &D_800E7DC0_projVerts, &D_8013FDB0_ships[i]);
        }
        if (pad & 0x4000) {
            sel++;
            Sound_PlaySE_800878D0(0);
        }
        if (pad & 0x1000) {
            sel--;
            Sound_PlaySE_800878D0(0);
        }
        if (sel < 9) {
            sel = (sel + 5) % 5;
            GalaxyMonkey_SetTextPalette_80138390(0);
            GalaxyMonkey_DrawText_801383A8(0x84, 0x94, D_8013EBA0_strNormalPlay, sel == 0 ? 0x808080 : 0x202020);
            GalaxyMonkey_DrawText_801383A8(0x4E, 0xA2, D_8013EBAC_strTimeAttack, sel == 1 ? 0x808080 : 0x202020);
            GalaxyMonkey_DrawText_801383A8(0xA2, 0xB0, D_8013EBC4_strHowTo, sel == 2 ? 0x808080 : 0x202020);
            GalaxyMonkey_DrawText_801383A8(0xA2, 0xBE, D_8013EBCC_strOption, sel == 3 ? 0x808080 : 0x202020);
            GalaxyMonkey_DrawText_801383A8(0xAE, 0xCC, D_8013EBD4_strExit, sel == 4 ? 0x808080 : 0x202020);
        } else {
            sel = sel % 2 + 10;
            GalaxyMonkey_SetTextPalette_80138390(1);
            GalaxyMonkey_DrawText_801383A8(0xA2, 0x9E, D_8013EBDC_strExitQ, 0x808080);
            GalaxyMonkey_SetTextPalette_80138390(0);
            GalaxyMonkey_DrawText_801383A8(0xAE, 0xAC, D_8013EB10_strYes, sel == 10 ? 0x808080 : 0x202020);
            GalaxyMonkey_DrawText_801383A8(0xB4, 0xBA, D_8013EB14_strNo, sel == 11 ? 0x808080 : 0x202020);
        }
        func_800286EC(0);
        func_8002E540(0);
        func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
        func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        func_80028CE0(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
        Cd_Manage_800125B8();
        switch (sel) {
        case 0:
            {
                GalaxyPlayState *st = &D_8013F420_playState;
                st->mode = 2;
                if ((D_8013FC38_players.held1 & D_8013FC38_players.changed1) & 0x860) {
                    D_8013FC38_players.pl[0].state = 1;
                    Sound_PlaySE_800878D0(0xA5);
                    st->clock = -1;
                } else if ((D_8013FC38_players.held2 & D_8013FC38_players.changed2) & 0x860) {
                    D_8013FC38_players.pl[1].state = 1;
                    Sound_PlaySE_800878D0(0xA5);
                    st->clock = -1;
                }
            }
            break;
        case 1:
            {
                GalaxyPlayState *st = &D_8013F420_playState;
                st->mode = 3;
                if ((D_8013FC38_players.held1 & D_8013FC38_players.changed1) & 0x860) {
                    D_8013FC38_players.pl[0].state = 1;
                    Sound_PlaySE_800878D0(0xA5);
                    st->clock = 0x2328;
                } else if ((D_8013FC38_players.held2 & D_8013FC38_players.changed2) & 0x860) {
                    D_8013FC38_players.pl[1].state = 1;
                    Sound_PlaySE_800878D0(0xA5);
                    st->clock = 0x2328;
                }
            }
            break;
        case 2:
            if (pad & 0x860) {
                Sound_PlaySE_800878D0(0xA5);
                return 1;
            }
            break;
        case 3:
            if (pad & 0x860) {
                Sound_PlaySE_800878D0(0xA5);
                GalaxyMonkey_OptionMenu_80136A34();
            }
            break;
        case 4:
            if (pad & 0x860) {
                Sound_PlaySE_800878D0(0xA5);
                sel = 11;
            }
            break;
        case 10:
            if (pad & 0x860) {
                Sound_PlaySE_800878D0(0xA5);
                GalaxyMonkey_SaveHighScores_801360C8();
                return -1;
            }
            break;
        case 11:
            if (pad & 0x860) {
                Sound_PlaySE_800878D0(0xA5);
                sel = 0;
            }
            break;
        }
        if (D_8013FC38_players.pl[0].state) {
            return 0;
        }
        if (D_8013FC38_players.pl[1].state) {
            return 0;
        }
    } while (idle < 601);
    return 1;
}
