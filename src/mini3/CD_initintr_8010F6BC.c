#include "ctx.h"

extern s32 D_801176F4;
extern s32 D_801176F0;
extern s32 D_80117704;
extern s32 D_80117700;
extern u8 D_8010FC48[];
extern void func_801111C0(void);
extern void func_801111F0(s32, u8 *);

void CD_initintr_8010F6BC(void) {
    D_801176F4 = 0;
    D_801176F0 = 0;
    D_80117704 = 0;
    D_80117700 = 0;
    func_801111C0();
    func_801111F0(2, D_8010FC48);
}
