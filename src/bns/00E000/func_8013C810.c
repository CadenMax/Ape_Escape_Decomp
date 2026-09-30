#include "ctx.h"
#include "game.h"

extern void Gfx_InitBuffers_8005D00C(void);
extern void func_80028370(int);
extern void func_8013C908(void);
extern void func_8013C974(void);
extern void func_8013CB50(void);
extern s32 func_8013F660(void);

extern s16 D_8013AF7E;
extern s32 D_8013F2B0;
extern s16 D_8013F2B4;
extern s32 D_8013F2B8;
extern Game D_800EC410;

s32 func_8013C810(void) {
    Gfx_InitBuffers_8005D00C();
    func_80028370(1);
    D_8013AF7E = 0xE;
    D_8013F2B0 = 0;
    D_8013F2B4 = 1;
    D_8013F2B8 = 0;
    func_8013C908();

    while (1) {
        switch (D_8013F2B0) {
        case 0:
            if (func_8013F660() < 0) {
                goto done;
            }
            break;
        case 1:
            func_8013C974();
            break;
        case 2:
            func_8013CB50();
            break;
        }
    }
done:
    D_800EC410.gameMode = 0x15;
    return 0;
}
