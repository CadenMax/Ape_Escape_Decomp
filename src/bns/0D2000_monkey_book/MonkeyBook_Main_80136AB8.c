#include "ctx.h"
#include "game.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

extern u8 D_801391C8_loadList[];
extern s16 D_801391BA_levelIdx;
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void MonkeyBook_Init_80136CC4(void);
extern s32 MonkeyBook_Update_80137470(void);
extern Game D_800EC410_game;
extern Unk8 D_80138EBC_clearRect;
extern s16 D_8013AF7E;
extern s16 D_801391B6_fadeState;
extern s16 D_8013AF90;

extern void Gfx_InitBuffers_8005D00C(void);
extern void func_80028370(s32);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern s32 MonkeyBook_UpdateFade_80138AEC(void);
extern void func_8014019C(void);
extern s32 func_80139F20(void);
extern void func_80139A54(s32);
extern void func_80139A80(void);
extern void func_800286EC(s32);
extern void func_8002E540(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void func_80028870(void *, s32, s32, s32);

s32 MonkeyBook_Main_80136AB8(void) {
    Unk8 rect;
    s16 var_s2;
    s32 temp;
    s32 idx;
    s32 i;
    DrawBuffer *buf;

    rect = D_80138EBC_clearRect;
    Load_StartList_80011194(D_801391C8_loadList);
    while (Load_Poll_800116C0() >= 0) {
        Cd_Manage_800125B8();
    }
    Gfx_InitBuffers_8005D00C();
    func_80028370(1);
    func_80028870(&rect, 0, 0, 0);
    func_800286EC(0);

    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    i = 0;
    buf = &D_800EC410_game.db[i];
    buf->draw.r0 = 0;
    buf->draw.g0 = 0;
    buf->draw.b0 = 0;
    i = 1;
    buf = &D_800EC410_game.db[i];
    buf->draw.r0 = 0;
    buf->draw.g0 = 0;
    buf->draw.b0 = 0;

    D_800EC410_game.bufIdx = 0;
    MonkeyBook_Init_80136CC4();

    while (1) {
        Pad_Update_80013254(2);
        Gfx_SwapBuffers_8005DF78();
        if (MonkeyBook_UpdateFade_80138AEC() < 0) {
            break;
        }
        if (MonkeyBook_Update_80137470() < 0) {
            // Repeated stores preserve GCC loop-invariant scheduling.
            D_801391B6_fadeState = 2;
            D_801391B6_fadeState = 2;
            D_801391B6_fadeState = 2;
        }
        func_800286EC(0);
        func_8002E540(0);
        idx = D_800EC410_game.bufIdx;
        D_800EC410_game.frame = D_800EC410_game.frame + 1;
        func_80028F1C(&D_800EC410_game.db[idx].disp);
        func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx].draw);
        func_80028CE0(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
    }
    D_800EC410_game.monkeyBookLevelIdx = D_801391BA_levelIdx;
    func_80028870(&rect, 0, 0, 0);
    func_800286EC(0);
    D_800EC410_game.gameMode = 0x15;
    return 0;
}
