#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

extern void func_8013EFBC(void);
extern void func_8013E340(void);
extern void ZakoAI_Type59_Update_8013D770(void);

void ZakoAI_Type59_80054B58(void) {
    switch (D_800EC410_game.level) {
    case 13:
        func_8013EFBC();
        break;
    case 29:
        func_8013E340();
        break;
    case 7:
    case 14:
        ZakoAI_Type59_Update_8013D770();
        break;
    }
}
