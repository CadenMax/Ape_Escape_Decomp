#include "ctx.h"

extern void func_8002E750(void);
extern void func_80031A18(void);
extern void func_800A14CC(void);
extern void Sound_Init_80086110(void);
extern void func_80028220(void);
extern void func_800110B0(void);
extern void func_80010AF0(void);
extern void func_8002B960(void *, void *);
extern void func_8002B4C0(void);
extern void func_8002F210(int);
extern void func_80012CA0(int);
extern void Mem_Init_8008C0FC(void);
extern void func_80020AA8(void);
extern void func_800285F4(void *);
extern void func_8002E7E0(void *);
extern void func_80011CF8(void);
extern void func_8005CFE0(void);
extern void func_8005CF54(void);
extern u8 D_800E5390[];
extern s32 D_800E55A0;

void func_8005CD70(void) {
    func_8002E750();
    func_80031A18();
    func_800A14CC();
    Sound_Init_80086110();
    func_80028220();
    func_800110B0();
    func_80010AF0();
    func_8002B960(D_800E5390, D_800E5390 + 0x22);
    func_8002B4C0();
    func_8002F210(0);
    func_80012CA0(0);
    Mem_Init_8008C0FC();
    func_80020AA8();
    func_800285F4(func_8005CFE0);
    func_8002E7E0(func_8005CF54);
    D_800E55A0 = 0;
    func_80011CF8();
}
