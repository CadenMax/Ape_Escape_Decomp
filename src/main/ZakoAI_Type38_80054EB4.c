#include "ctx.h"
#include "game.h"

extern Game D_800EC410;

extern void func_8013EA18(void);
extern void func_8013D51C(void);
extern void func_8013ECD4(void);

void ZakoAI_Type38_80054EB4(void) {
    switch (D_800EC410.level) {
    case 11:
        func_8013EA18();
        break;
    case 12:
        func_8013D51C();
        break;
    case 13:
        func_8013ECD4();
        break;
    }
}
