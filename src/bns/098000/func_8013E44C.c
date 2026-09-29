#include "ctx.h"

typedef struct Unk8013E730 {
    u8 unk00[0x73];
    u8 unk73;
    u8 unk74[0x10];
} Unk8013E730;

typedef struct Unk8013E44C {
    u8 unk00[0x24];
    u8 unk24[0x2C];
    u32 unk50;
    u8 unk54[0x1C];
    u8 unk70;
    u8 unk71[0x13];
} Unk8013E44C;

extern void func_800573C0(void *, int, int, int);
extern void Sound_PlaySE_800878D0(int);
extern void func_8013E27C(Unk8013E44C *);
extern void func_8013E310(int);
extern void func_8013D2D0(void *);
extern void func_8013DA84(Unk8013E44C *);
extern void func_8013E3B8(Unk8013E730 *);

void func_8013E44C(Unk8013E44C *arg0) {
    u32 temp_v1;

    temp_v1 = arg0->unk50 >> 0x1C;
    if (temp_v1 == 0xB) {
        func_800573C0(arg0, 0, 0, 0);
        Sound_PlaySE_800878D0(0x5F);
        Sound_PlaySE_800878D0(0x15);
        func_8013E27C(arg0);
        func_8013E310(arg0->unk70);
        func_8013D2D0(&arg0->unk24);
        func_8013DA84(arg0);
        return;
    }
    if (temp_v1 == 1) {
        func_8013E3B8((Unk8013E730 *) arg0);
    }
}
