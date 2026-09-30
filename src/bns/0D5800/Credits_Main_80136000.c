#include "ctx.h"
#include "game.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

extern Game D_800EC410_game;
extern Unk8 D_80137830_clearRect;
extern u8 D_80137840_loadListEnd1[];
extern u8 D_80137860_loadListEnd2[];

extern void Gfx_InitBuffers_8005D00C(void);
extern void func_80028370(s32);
extern void func_80028870(void *, s32, s32, s32);
extern void func_800286EC(s32);
extern void Load_StartList_80011194(void *);
extern s32 Load_Poll_800116C0(void);
extern void Cd_Manage_800125B8(void);
extern void func_8002E540(s32);
extern void Sound_StopSEResetVolume_80086248(void);
extern void Credits_Init_80136590(void);
extern void Credits_ClearParticles_80136E58(void);
extern void Credits_InitMesh_80137374(void);
extern void Pad_Update_80013254(s32);
extern void Gfx_SwapBuffers_8005DF78(void);
extern void DebugText_Reset_8008C470(void);
extern s32 Credits_Update_80136730(void);
extern void func_80028F1C(void *);
extern void func_80028D50(void *);
extern void func_80028CE0(void *);
extern void Sound_StopAndUnload_800870A8(s32);

s32 Credits_Main_80136000(void) {
    Unk8 sp10;
    s32 idx;
    s32 i;
    DrawBuffer *p;

    sp10 = D_80137830_clearRect;
    Gfx_InitBuffers_8005D00C();
    func_80028370(1);
    func_80028870(&sp10, 0, 0, 0);
    func_800286EC(0);
    if (D_800EC410_game.gameMode == 0x1D) {
        Load_StartList_80011194(D_80137840_loadListEnd1);
    } else {
        Load_StartList_80011194(D_80137860_loadListEnd2);
    }
    while (Load_Poll_800116C0() == 0) {
        Cd_Manage_800125B8();
        func_8002E540(2);
    }
    Sound_StopSEResetVolume_80086248();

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
    Credits_Init_80136590();
    Credits_ClearParticles_80136E58();
    Credits_InitMesh_80137374();

    while (1) {
        Pad_Update_80013254(0);
        Gfx_SwapBuffers_8005DF78();
        DebugText_Reset_8008C470();
        if (Credits_Update_80136730() != 0) {
            break;
        }
        func_800286EC(0);
        func_8002E540(2);
        idx = D_800EC410_game.bufIdx;
        D_800EC410_game.frame = D_800EC410_game.frame + 1;
        func_80028F1C(&D_800EC410_game.db[idx].disp);
        func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx]);
        func_80028CE0(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
    }
    Sound_StopAndUnload_800870A8(1);
    if (D_800EC410_game.gameMode == 0x1D) {
        D_800EC410_game.gameMode = 0x1A;
        D_800EC410_game.cutscene = 5;
    } else {
        D_800EC410_game.gameMode = 0x1A;
        D_800EC410_game.cutscene = 6;
    }
    return 0;
}
