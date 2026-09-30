#include "ctx.h"
#include "game.h"

typedef struct {
    u8 pad[0x10];
    u32 flags;
} Unk4F4;

extern Game D_800EC410_game;
extern Unk4F4 *D_8013C4F4_scene;

extern void Cutscene_CopyFrontBuffer_801367F0(void);
extern void func_800286EC(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void Cutscene_DrawBars_8009BAA8(s32, s32, s32);
extern void func_8002E540(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);

void Cutscene_FadeInBars_80136F08(void) {
    s32 i = 0;

    if ((D_8013C4F4_scene->flags >> 3) & 1) {
        D_800EC410_game.bufIdx ^= 1;
        Cutscene_CopyFrontBuffer_801367F0();
        func_800286EC(i);
        D_800EC410_game.db[1].draw.isbg = 0;
        D_800EC410_game.db[0].draw.isbg = 0;
        do {
            Gfx_SwapBuffers_8005DF78();
            Cutscene_DrawBars_8009BAA8(0x1E, 0x1E, i);
            func_800286EC(0);
            func_8002E540(0);
            func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
            func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
            func_80028CE0(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
            i += 4;
        } while (i < 0x100);
        D_800EC410_game.db[1].draw.isbg = 1;
        D_800EC410_game.db[0].draw.isbg = 1;
    }
}
