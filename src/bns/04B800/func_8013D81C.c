#include "ctx.h"

typedef struct Unk8013D870 {
    u8 pad0[0x5E];
    s16 unk5E;
    u8 pad60[0x80 - 0x60];
    s8 unk80;
    u8 unk81;
} Unk8013D870;

extern u8 D_80140B80[];
extern u8 D_80140BB8[];
extern s32 D_80140BC0;

extern void func_80072078(void *);
extern void func_8007CE24(void *);
extern void func_80052058(Unk8013D870 *, s32);

void func_8013D81C(Unk8013D870 *arg0) {
    func_80072078(D_80140B80);
    func_8007CE24(D_80140BB8);
    func_80052058(arg0, 0x80);
    arg0->unk5E = 1;
    D_80140BC0 = 0;
}
