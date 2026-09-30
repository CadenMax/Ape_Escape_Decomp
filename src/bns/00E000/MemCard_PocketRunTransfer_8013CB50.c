#include "ctx.h"
#include "game.h"

typedef struct Unk8 {
    u8 b[8];
} Unk8;

extern s32 D_8013F2B0_pocketScreen, D_8013F2B8_transferRow;
extern void Save_PackHeader_80095E24(void);
extern void MemCard_PocketTransferThread_8013D784(void);
extern void MemCard_ThreadStart_80141A40(void *);
extern Game D_800EC410_game;
extern Unk8 D_8013EF10_pocketClearRect;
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

extern void MemCard_PocketStartCheck_8013D1BC(void);
extern s32 MemCard_PocketTransferUpdate_8013D238(void);
extern void MemCard_ThreadRun_80141B30(void);
extern void MemCard_ThreadStop_80141AE4(void);
extern void Card_Request_80010000(s32, s32);

s32 MemCard_PocketRunTransfer_8013CB50(void) {
    Unk8 sp10;
    s16 var_s2;
    s32 temp;
    s32 idx;
    s32 i;
    DrawBuffer *p;

    sp10 = D_8013EF10_pocketClearRect;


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
    MemCard_PocketStartCheck_8013D1BC();
    MemCard_ThreadStart_80141A40(MemCard_PocketTransferThread_8013D784);
    D_8013AF90_fadeLevel = 0x1E;
    D_8013AF8E_fadeState = 0;
    D_8013F2B8_transferRow = 0;

    while (1) {
        Pad_Update_80013254(2);
        Gfx_SwapBuffers_8005DF78();
        if (MemCard_UpdateFade_8013A64C() < 0) {
            break;
        }
        if (MemCard_PocketTransferUpdate_8013D238() != 0) {
            /* Repeated stores preserve GCC loop-invariant scheduling. */
            D_8013AF8E_fadeState = 2;
            D_8013AF8E_fadeState = 2;
            D_8013AF8E_fadeState = 2;
        }
        MemCard_ThreadRun_80141B30();
        func_800286EC(0);
        func_8002E540(0);
        idx = D_800EC410_game.bufIdx;
        D_800EC410_game.frame = D_800EC410_game.frame + 1;
        func_80028F1C(&D_800EC410_game.db[idx].disp);
        func_80028D50(&D_800EC410_game.db[D_800EC410_game.bufIdx]);
        func_80028CE0(&D_800EC410_game.db[D_800EC410_game.bufIdx].ot[0xFFF]);
    }
    MemCard_ThreadStop_80141AE4();
    Card_Request_80010000(9, 0);
    func_80028870(&sp10, 0, 0, 0);
    func_800286EC(0);
    Save_PackHeader_80095E24();
    D_8013F2B0_pocketScreen = 0;
    return 0;
}
