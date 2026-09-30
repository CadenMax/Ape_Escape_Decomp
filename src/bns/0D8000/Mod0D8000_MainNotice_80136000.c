#include "ctx.h"
#include "game.h"
#include "pad.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

extern u8 D_80136CF8_noticeLoadList[];
extern s16 D_80136CF0_page;
extern void Mod0D8000_DrawNoticePages_801362B8(void);
extern s16 D_801391BA;
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void func_80136CC4(void);
extern s32 func_80137470(void);
extern s16 D_80136CF4_fadeLevel;
extern Pad D_800E53E0_pad;
extern void Sound_PlaySE_800878D0(s32);
extern void Mod0D8000_DrawPicture_8013690C(void);
extern Game D_800EC410_game;
extern Unk8 D_80136CE0_clearRect;
extern s16 D_8013AF7E;
extern s16 D_80136CF2_fadeState;
extern s16 D_8013AF90;

extern void Gfx_InitBuffers_8005D00C(void);
extern void func_80028370(s32);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern s32 Mod0D8000_UpdateFade_80136A28(void);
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

s32 Mod0D8000_MainNotice_80136000(void) {
    Unk8 sp10;
    s16 var_s2;
    s32 temp;
    s32 idx;
    s32 i;
    DrawBuffer *p;

    sp10 = D_80136CE0_clearRect;
    Load_StartList_80011194(D_80136CF8_noticeLoadList);
    while (Load_Poll_800116C0() >= 0) {
        Cd_Manage_800125B8();
        func_8002E540(2);
    }
    func_800286EC(0);
    Gfx_InitBuffers_8005D00C();
    func_80028370(1);
    func_80028870(&sp10, 0, 0, 0);
    func_800286EC(0);

    D_800EC410_game.db[1].draw.isbg = 1;
    D_800EC410_game.db[0].draw.isbg = 1;
    i = 0;
    p = &D_800EC410_game.db[i];
    p->draw.r0 = 0;
    p->draw.g0 = 0;
    p->draw.b0 = 0;
    i = 1;
    p = &D_800EC410_game.db[i];
    p->draw.r0 = 0;
    p->draw.g0 = 0;
    p->draw.b0 = 0;

    D_800EC410_game.bufIdx = 0;
    D_800EC410_game.debugText |= 2;
    D_80136CF2_fadeState = 0;
    D_80136CF4_fadeLevel = 0x1E;

    while (1) {
        Pad_Update_80013254(2);
        Gfx_SwapBuffers_8005DF78();
        if (Mod0D8000_UpdateFade_80136A28() < 0) {
            if (D_80136CF0_page == 1) {
                break;
            }
            D_80136CF0_page = 1;
            D_80136CF2_fadeState = 0;
            D_80136CF4_fadeLevel = 0x1E;
        }
        if (D_80136CF2_fadeState == 1 && (D_800E53E0_pad.changed & D_800E53E0_pad.held & 0x860)) {
            Sound_PlaySE_800878D0(2);
            D_80136CF2_fadeState = 2;
            D_80136CF4_fadeLevel = 0;
        }
        Mod0D8000_DrawNoticePages_801362B8();
        func_800286EC(0);
        func_8002E540(2);
        idx = D_800EC410_game.bufIdx;
        D_800EC410_game.frame = D_800EC410_game.frame + 1;
        func_80028F1C(&D_800EC410_game.db[idx].disp);
        func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx]);
        func_80028CE0(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
    }
    D_800EC410_game.gameMode = 0xD;
    func_80028870(&sp10, 0, 0, 0);
    func_800286EC(0);
    return 0;
}
