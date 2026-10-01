#include "ctx.h"
#include "pad.h"

extern void func_8002E750(void);
extern void func_80031A18(void);
extern void Snd_Init_800A14CC(void);
extern void Sound_Init_80086110(void);
extern void func_80028220(void);
extern void Cd_InitManager_800110B0(void);
extern void Card_Init_80010AF0(void);
extern void func_8002B960(void *, void *);
extern void func_8002B4C0(void);
extern void func_8002F210(int);
extern void Pad_Setup_80012CA0(int);
extern void Mem_Init_8008C0FC(void);
extern void Gte_SetProjection_80020AA8(void);
extern void func_800285F4(void *);
extern void func_8002E7E0(void *);
extern void Cd_LoadFileTable_80011CF8(void);
extern void Game_DrawSyncCallback_8005CFE0(void);
extern void Game_VSyncCallback_8005CF54(void);
extern PadRecv D_800E5390_padBufs[2];
extern s32 D_800E55A0_padActionStickMode;

void Game_InitSystem_8005CD70(void) {
    func_8002E750();
    func_80031A18();
    Snd_Init_800A14CC();
    Sound_Init_80086110();
    func_80028220();
    Cd_InitManager_800110B0();
    Card_Init_80010AF0();
    func_8002B960(&D_800E5390_padBufs[0], &D_800E5390_padBufs[1]);
    func_8002B4C0();
    func_8002F210(0);
    Pad_Setup_80012CA0(0);
    Mem_Init_8008C0FC();
    Gte_SetProjection_80020AA8();
    func_800285F4(Game_DrawSyncCallback_8005CFE0);
    func_8002E7E0(Game_VSyncCallback_8005CF54);
    D_800E55A0_padActionStickMode = 0;
    Cd_LoadFileTable_80011CF8();
}
