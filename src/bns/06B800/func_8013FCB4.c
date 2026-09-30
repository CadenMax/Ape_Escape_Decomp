#include "ctx.h"
#include "zako.h"

extern void Zako_LoadModel_80052058(Zako *, s32);
extern void func_80072078(s32);
extern void func_8007CE24(void *);
extern u8 D_801438A8;

void func_8013FCB4(Zako *arg0) {
    Zako_LoadModel_80052058(arg0, 0x82);
    func_80072078(arg0->hit[0]);
    func_8007CE24(&D_801438A8);
    arg0->state = 6;
    arg0->velY = 0;
}
