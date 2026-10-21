#include "ctx.h"
#include "cutscene.h"
#include "game.h"

typedef struct {
    s16 x, y, w, h;
} GRect;

typedef struct {
    u8 r, g, b, cd;
} Col;

extern Game D_800EC410_game;
extern Scene *D_8013C4F4_scene;
extern s32 D_8013C524_vsyncRate;

extern void DrawSync(s32);
extern void VSync(s32);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(u32 *);
extern void Cutscene_CopyFrontBuffer_801367F0(void);
extern void SetDefDrawEnv(void *, s32, s32, s32, s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void Cutscene_CmdFadeTile_801383D4(GRect *, Col *);

void Cutscene_FadeOut_80137050(s32 arg0) {
    Col col;
    GRect r;
    s32 n;
    s32 i;

    if ((D_8013C4F4_scene->hdr.flags.w >> 3) & 1) {
        n = 0x100;
    } else {
        n = (arg0 != 0) << 8;
    }

    switch (D_8013C4F4_scene->fadeType) {
    case 2:
    case 3:
    case 6:
        col.cd = 1;
        break;
    case 1:
    case 4:
    case 5:
        col.cd = 2;
        break;
    case 0:
    case 7:
    case 8:
        n = 1;
        col.cd = 0;
        break;
    }

    DrawSync(0);
    VSync(D_8013C524_vsyncRate);
    i = 0;
    PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
    PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
    Cutscene_CopyFrontBuffer_801367F0();
    SetDefDrawEnv(&D_800EC410_game.db[0].draw, i, i, 0x180, 0x100);
    SetDefDrawEnv(&D_800EC410_game.db[1].draw, i, 0x100, 0x180, 0x100);
    D_800EC410_game.db[1].draw.isbg = 0;
    D_800EC410_game.db[0].draw.isbg = 0;
    Gfx_SwapBuffers_8005DF78();
    DrawSync(i);

    for (; i < n; i += 4) {
        col.b = i;
        col.g = i;
        col.r = i;
        Cutscene_CmdFadeTile_801383D4(&r, &col);
        DrawSync(0);
        VSync(D_8013C524_vsyncRate);
        PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
        PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);

        if (col.cd == 0) {
            return;
        }

        Gfx_SwapBuffers_8005DF78();
    }

    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
}
