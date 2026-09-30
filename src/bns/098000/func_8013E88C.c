#include "ctx.h"

extern void Zako_Kill_80051EB8(int, int);
extern void func_80072078(void *);
extern void func_8007CE24(void *);
extern void func_8013E730(void);

extern u8 D_80140D00[];
extern u8 D_80140D38[];

void func_8013E88C(int arg0) {
    Zako_Kill_80051EB8(arg0, 0);
    func_80072078(D_80140D00);
    func_8007CE24(D_80140D38);
    func_8013E730();
}
