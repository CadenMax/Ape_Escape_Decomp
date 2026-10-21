#include "ctx.h"
#include "cd.h"
#include "game.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

extern Game D_800EC410_game;
extern CdManager D_800E3950_cd;

extern void ClearImage2(Rect *, s32, s32, s32);
extern void DrawSync(s32);
extern void VSync(s32);
extern void Load_StartTable_80011104(s32, s32);
extern void PutDispEnv(void *);
extern void PutDrawEnv(void *);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);

// Starts D_800A7200_loadTables entry 0 (entries are {file, kind, dest}; entry 0 is HED file 0x11, kind 1 = TIM list
// in Load_HandleFile), then shows it until the list has moved past that file, 0xD3 frames have passed and the
// rest of the list has loaded. Screen 2 does the same with entry 6 (HED file 0x12).
s32 Boot_ShowScreen1_801362A8(void) {
    Rect rect;
    s32 timer;
    s32 loading;

    rect.x = 0;
    rect.y = 0;
    rect.w = 0x280;
    rect.h = 0x100;
    ClearImage2(&rect, 0, 0, 0);
    DrawSync(0);
    rect.x = 0;
    rect.y = 0x100;
    rect.w = 0x280;
    rect.h = 0x100;
    ClearImage2(&rect, 0, 0, 0);
    DrawSync(0);
    VSync(0);
    Load_StartTable_80011104(0, 0);

    D_800EC410_game.bufIdx = 1;
    D_800EC410_game.prim = (void *)D_800EC410_game.db[D_800EC410_game.bufIdx].primBase; // the word after the OT
    PutDispEnv(&D_800EC410_game.db[1].disp);
    timer = -1;
    loading = 1;
    PutDrawEnv(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);

    while (1) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();

        if (loading != 0) {
            if (Load_Poll_800116C0() < 0) {
                loading = 0;
            }
        }

        if (D_800E3950_cd.listIdx != 0) {
            if (timer < 0) {
                timer = 0;
            }
        }

        if (timer >= 0) {
            timer++;
            if (timer >= 0xD3) {
                if (loading == 0) {
                    break;
                }
            }
        }

        Cd_Manage_800125B8();
        DrawSync(0);
        VSync(0);
    }

    return 0;
}
