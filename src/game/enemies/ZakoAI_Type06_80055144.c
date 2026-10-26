// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_ZakoAI_SetupOnly_80055348
#include "ctx.h"
#include "game.h"
#include "zako.h"

// Declared as taking no arguments (the definition takes 1): the shipped code in this file needs it.
void ZakoAI_SetupOnly_80055348(void);

extern void func_801412FC(void);

void ZakoAI_Type06_80055144(void) {
    if (D_800EC410_game.stage == 0x16) {
        func_801412FC();
    } else {
        ZakoAI_SetupOnly_80055348();
    }
}
