#include "ctx.h"
#include "game.h"

extern void Gfx_InitBuffers_8005D00C(void);
extern void ResetGraph(int);
extern void CardMenu_PocketGetStats_8013C908(void);
extern void CardMenu_PocketRunDownload_8013C974(void);
extern void CardMenu_PocketRunTransfer_8013CB50(void);
extern s32 CardMenu_PocketRunMenu_8013F660(void);

extern s16 D_8013AF7E_state;
extern s32 D_8013F2B0_pocketScreen;
extern s16 D_8013F2B4_notPocketStation;
extern s32 D_8013F2B8_transferRow;
extern Game D_800EC410_game;

s32 CardMenu_RunPocketStation_8013C810(void) {
    Gfx_InitBuffers_8005D00C();
    ResetGraph(1);
    D_8013AF7E_state = 0xE;
    D_8013F2B0_pocketScreen = 0;
    D_8013F2B4_notPocketStation = 1;
    D_8013F2B8_transferRow = 0;
    CardMenu_PocketGetStats_8013C908();

    while (1) {
        switch (D_8013F2B0_pocketScreen) {
        case 0:
            if (CardMenu_PocketRunMenu_8013F660() < 0) {
                goto done;
            }
            break;
        case 1:
            CardMenu_PocketRunDownload_8013C974();
            break;
        case 2:
            CardMenu_PocketRunTransfer_8013CB50();
            break;
        }
    }
done:
    D_800EC410_game.gameMode = 0x15;
    return 0;
}
