#include "ctx.h"
#include "monkey.h"

extern Monkey *D_800B4DC8_curMonkey;
extern void func_80037570(void);
extern void func_80037928(void);

void func_800378E0(void) {
    if (D_800B4DC8_curMonkey->unk79 == 1) {
        func_80037570();
    } else {
        func_80037928();
    }
}
