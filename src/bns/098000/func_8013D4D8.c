#include "ctx.h"

typedef struct Unk8013D4D8 {
    u8 unk00[0x24];
    u8 unk24[0x2C];
    u32 unk50;
} Unk8013D4D8;

extern void func_8013D2D0(void *);
extern void func_8013D3E4(Unk8013D4D8 *);
extern void func_8013D43C(Unk8013D4D8 *);

void func_8013D4D8(Unk8013D4D8 *arg0) {
    u32 temp;

    temp = arg0->unk50 >> 0x1C;
    if (temp == 0xB) {
        func_8013D2D0(&arg0->unk24);
        func_8013D3E4(arg0);
        return;
    }
    if (temp == 1) {
        func_8013D43C(arg0);
    }
}
