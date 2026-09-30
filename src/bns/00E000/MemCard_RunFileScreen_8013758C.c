#include "ctx.h"
#include "game.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

extern s16 D_8013AF7A_actionCursor, D_8013AF78_fileListMode, D_8013AF7C_choosingSlot, D_8013AF88, D_8013AF8A;
extern void MemCard_StartCheck_80137DC0(s32);
extern void MemCard_CardThread_801382B4(void);
extern void MemCard_ThreadStart_80141A40(void (*)(void));
extern s32 MemCard_FileScreenUpdate_80137E34(void);
extern Game D_800EC410_game;
extern Unk8 D_8013A9EC_clearRect;
extern s16 D_8013AF7E_state;
extern s16 D_8013AF8E_fadeState;
extern s16 D_8013AF90_fadeLevel;

extern void Gfx_InitBuffers_8005D00C(void);
extern void func_80028370(s32);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern s32 MemCard_UpdateFade_8013A64C(void);
extern void func_8014019C(void);
extern s32 MemCard_YesNoInput_80139F20(void);
extern void MemCard_DrawMainWindow_80139A54(s32);
extern void MemCard_DrawBackground_80139A80(void);
extern void func_800286EC(s32);
extern void func_8002E540(s32);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void func_80028870(void *, s32, s32, s32);

extern void MemCard_MenuInit_8013730C(void);
extern s32 MemCard_MenuUpdate_80137454(void);
extern void MemCard_ThreadRun_80141B30(void);
extern void MemCard_ThreadStop_80141AE4(void);
extern void Card_Request_80010000(s32, s32);

s32 MemCard_RunFileScreen_8013758C(s32 caller) {
    s16 nextMode;
    s32 temp;
    s32 idx;
    s32 i;
    DrawBuffer *p;

    Gfx_InitBuffers_8005D00C();
    func_80028370(1);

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

    D_8013AF7A_actionCursor = 0;
    D_8013AF78_fileListMode = 5;
    D_8013AF7C_choosingSlot = 0;
    D_8013AF88 = 0;
    D_800EC410_game.bufIdx = 0;
    D_8013AF8A = 0;
    MemCard_StartCheck_80137DC0(0);
    MemCard_ThreadStart_80141A40(MemCard_CardThread_801382B4);
    D_8013AF8E_fadeState = 0;
    D_8013AF90_fadeLevel = 0x1E;

    while (1) {
        Pad_Update_80013254(2);
        Gfx_SwapBuffers_8005DF78();
        if (MemCard_UpdateFade_8013A64C() < 0) {
            break;
        }
        temp = MemCard_FileScreenUpdate_80137E34();
        if (temp < 0) {
            switch (temp) {
            case -4:
                if (caller < 0) nextMode = 3;
                else if (caller == 0x23) nextMode = 0x23;
                else nextMode = 0x15;
                break;
            case -1:
                if (caller < 0) nextMode = 0xD;
                else if (caller == 0x23) nextMode = 0;
                else nextMode = 0x15;
                break;
            case -2: nextMode = 3; break;
            case -5: nextMode = 0; break;
            }
            // Repeated stores preserve GCC loop-invariant scheduling.
            D_8013AF8E_fadeState = 2;
            D_8013AF8E_fadeState = 2;
            D_8013AF8E_fadeState = 2;
        }
        func_800286EC(0);
        func_8002E540(0);
        MemCard_ThreadRun_80141B30();
        idx = D_800EC410_game.bufIdx;
        D_800EC410_game.frame = D_800EC410_game.frame + 1;
        func_80028F1C(&D_800EC410_game.db[idx].disp);
        func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx]);
        func_80028CE0(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
    }
    D_800EC410_game.gameMode = nextMode;
    MemCard_ThreadStop_80141AE4();
    Card_Request_80010000(9, 0);
    return 0;
}
