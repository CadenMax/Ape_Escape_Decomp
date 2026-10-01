#include "ctx.h"
#include "game.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} UnkRect;

extern Game D_800EC410_game;
extern s16 D_800A8608_nowLoadingTables[];
extern s32 D_800A85EC_strNowLoading;

extern void func_80028870(UnkRect *, s32, s32, s32);
extern void func_800286EC(s32);
extern void Cd_ReadFile_800112E4(u16, s32);
extern void Cd_Sync_8001256C(s32);
extern void Tim_LoadList_80068D70(s32);
extern void Gfx_InitBuffers_8005D00C(void);
extern void func_80028370(s32);
extern void Load_StartTable_80011104(s32, s16);
extern void Gfx_SwapBuffers_8005DF78(void);
extern s32 Load_Poll_800116C0(void);
extern void Text_SetPos_8008DE90(s32, s32);
extern void Text_Print_8008DEA8(s32 *);
extern void Cd_Manage_800125B8(void);
extern void func_8002E540(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);

s32 Load_NowLoading_80011754(void) {
    UnkRect rect;
    OtBuf *entry;
    s32 i;

    rect.x = 0;
    rect.y = 0;
    rect.w = 0x180;
    rect.h = 0x100;
    func_80028870(&rect, 0, 0, 0);
    rect.x = 0;
    rect.y = 0x100;
    rect.w = 0x180;
    rect.h = 0x100;
    func_80028870(&rect, 0, 0, 0);
    func_800286EC(0);
    Cd_ReadFile_800112E4(6, 0x80154000);
    Cd_Sync_8001256C(0);
    Tim_LoadList_80068D70(0x80154000);
    func_800286EC(0);
    Gfx_InitBuffers_8005D00C();
    func_80028370(1);

    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    D_800EC410_game.bufIdx = 0;
    i = 0;
    Load_StartTable_80011104(0, D_800A8608_nowLoadingTables[i]);

    while (1) {
        Gfx_SwapBuffers_8005DF78();
        if (Load_Poll_800116C0() < 0) {
            i++;
            if (D_800A8608_nowLoadingTables[i] < 0) {
                return 0;
            }
            Load_StartTable_80011104(0, D_800A8608_nowLoadingTables[i]);
        }
        if (D_800EC410_game.frame % 40 >= 0x15U) {
            Text_SetPos_8008DE90(0x6E, 0xB4);
            Text_Print_8008DEA8(&D_800A85EC_strNowLoading);
        }
        Cd_Manage_800125B8();
        func_800286EC(0);
        func_8002E540(0);
        D_800EC410_game.frame++;
        func_80028F1C(&D_800EC410_game.db[D_800EC410_game.bufIdx].disp);
        func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        entry = (OtBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
        func_80028CE0(&entry->ot[0xFFF]);
    }
}
