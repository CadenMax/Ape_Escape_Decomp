#include "ctx.h"
#include "cutscene.h"
#include "game.h"

extern Game D_800EC410_game;
extern Scene *D_8013C4F4_scene;

extern void Cutscene_CopyFrontBuffer_801367F0(void);
extern void DrawSync(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void Cutscene_DrawBars_8009BAA8(s32, s32, s32);
extern void VSync(s32);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void DrawOTag(void *);

void Cutscene_FadeInBars_80136F08(void) {
    s32 i = 0;

    if ((D_8013C4F4_scene->hdr.flags.w >> 3) & 1) {
        D_800EC410_game.bufIdx ^= 1;
        Cutscene_CopyFrontBuffer_801367F0();
        DrawSync(i);
        D_800EC410_game.db[1].draw.isbg = 0;
        D_800EC410_game.db[0].draw.isbg = 0;

        do {
            Gfx_SwapBuffers_8005DF78();
            Cutscene_DrawBars_8009BAA8(0x1E, 0x1E, i);
            DrawSync(0);
            VSync(0);
            PutDispEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
            PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
            DrawOTag(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
            i += 4;
        } while (i < 0x100);

        D_800EC410_game.db[1].draw.isbg = 1;
        D_800EC410_game.db[0].draw.isbg = 1;
    }
}
