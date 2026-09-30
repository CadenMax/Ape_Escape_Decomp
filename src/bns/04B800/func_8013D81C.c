#include "ctx.h"
#include "zako.h"

extern u8 D_80140B80[];
extern u8 D_80140BB8[];
extern s32 D_80140BC0;

extern void func_80072078(void *);
extern void func_8007CE24(void *);
extern void Zako_LoadModel_80052058(Zako *, s32);

void func_8013D81C(Zako *arg0) {
    func_80072078(D_80140B80);
    func_8007CE24(D_80140BB8);
    Zako_LoadModel_80052058(arg0, 0x80);
    arg0->unk5E = 1;
    D_80140BC0 = 0;
}
