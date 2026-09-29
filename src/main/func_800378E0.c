#include "ctx.h"

typedef struct Struct800B4DC8 {
    u8 pad[0x79];
    u8 unk79;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;
extern void func_80037570(void);
extern void func_80037928(void);

void func_800378E0(void) {
    if (D_800B4DC8_curMonkey->unk79 == 1) {
        func_80037570();
    } else {
        func_80037928();
    }
}
