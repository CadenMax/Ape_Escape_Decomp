#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_8013FC98(void);
extern void func_8013EA38(void);
extern void ZakoAI_Type2F_Update_8013DAEC(void);

void ZakoAI_Type2F_80054C7C(void) {
    switch (D_800EC410_game.stage) {
    case 3:
    case 33:
        func_8013FC98();
        break;
    case 15:
        func_8013EA38();
        break;
    case 7:
    case 14:
        ZakoAI_Type2F_Update_8013DAEC();
        break;
    }
}
