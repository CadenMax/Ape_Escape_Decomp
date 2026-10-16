#include "ctx.h"
#include "pad.h"

extern void ResetCallback(void);
extern void InitGeom(void);
extern void Snd_Init_800A14CC(void);
extern void Sound_Init_80086110(void);
extern void CdInit(void);
extern void Cd_InitManager_800110B0(void);
extern void Card_Init_80010AF0(void);
extern void PadInitDirect(void *, void *);
extern void PadStartCom(void);
extern void ChangeClearPAD(int);
extern void Pad_Setup_80012CA0(int);
extern void Mem_Init_8008C0FC(void);
extern void Gte_SetProjection_80020AA8(void);
extern void DrawSyncCallback(void *);
extern void VSyncCallback(void *);
extern void Cd_LoadFileTable_80011CF8(void);
extern void Game_DrawSyncCallback_8005CFE0(void);
extern void Game_VSyncCallback_8005CF54(void);
extern PadRecv D_800E5390_padBufs[2];
extern s32 D_800E55A0_padActionStickMode;

void Game_InitSystem_8005CD70(void) {
    ResetCallback();
    InitGeom();
    Snd_Init_800A14CC();
    Sound_Init_80086110();
    CdInit();
    Cd_InitManager_800110B0();
    Card_Init_80010AF0();
    PadInitDirect(&D_800E5390_padBufs[0], &D_800E5390_padBufs[1]);
    PadStartCom();
    ChangeClearPAD(0);
    Pad_Setup_80012CA0(0);
    Mem_Init_8008C0FC();
    Gte_SetProjection_80020AA8();
    DrawSyncCallback(Game_DrawSyncCallback_8005CFE0);
    VSyncCallback(Game_VSyncCallback_8005CF54);
    D_800E55A0_padActionStickMode = 0;
    Cd_LoadFileTable_80011CF8();
}
