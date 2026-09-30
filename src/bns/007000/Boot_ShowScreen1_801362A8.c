#include "ctx.h"
#include "game.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

typedef struct {
    u8 unk0[0x20];
    s32 unk20;
} Bar;

extern Game D_800EC410_game;
extern Bar D_800E3950_cd;

extern void func_80028900(Rect *, s32, s32, s32);
extern void func_800286EC(s32);
extern void func_8002E540(s32);
extern void Load_StartTable_80011104(s32, s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);

// Replaces the old "logo movies" guess: D_800A7200_loadTables list entries are {file, kind, dest} and kind 1 = TIM list (Load_HandleFile), so screens 1 and 2 are still images from HED files 0x11 and 0x12.
s32 Boot_ShowScreen1_801362A8(void) {
    Rect sp10;
    s32 var_s1;
    s32 var_s2;

    sp10.x = 0;
    sp10.y = 0;
    sp10.w = 0x280;
    sp10.h = 0x100;
    func_80028900(&sp10, 0, 0, 0);
    func_800286EC(0);
    sp10.x = 0;
    sp10.y = 0x100;
    sp10.w = 0x280;
    sp10.h = 0x100;
    func_80028900(&sp10, 0, 0, 0);
    func_800286EC(0);
    func_8002E540(0);
    Load_StartTable_80011104(0, 0);

    D_800EC410_game.bufIdx = 1;
    D_800EC410_game.prim = (void *)D_800EC410_game.db[D_800EC410_game.bufIdx].primBase; // the word after the OT
    func_80028F1C(&D_800EC410_game.db[1].disp);
    var_s1 = -1;
    var_s2 = 1;
    func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);

    while (1) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();
        if (var_s2 != 0) {
            if (Load_Poll_800116C0() < 0) {
                var_s2 = 0;
            }
        }
        if (D_800E3950_cd.unk20 != 0) {
            if (var_s1 < 0) {
                var_s1 = 0;
            }
        }
        if (var_s1 >= 0) {
            var_s1++;
            if (var_s1 >= 0xD3) {
                if (var_s2 == 0) {
                    break;
                }
            }
        }
        Cd_Manage_800125B8();
        func_800286EC(0);
        func_8002E540(0);
    }
    return 0;
}
