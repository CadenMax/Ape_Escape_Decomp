#include "ctx.h"

typedef struct Unk800B8D80 {
    u8 unk0[0x20];
    s16 unk20;
    s16 unk22;
    s8 unk24;
    s8 unk25;
    s8 unk26;
    s8 unk27;
    s8 unk28;
    s8 unk29;
} Unk800B8D80;

typedef struct Unk800E6990 {
    u8 unk0[0x6A];
    u16 unk6A;
} Unk800E6990;

extern Unk800B8D80 D_800B8D80;
extern Unk800E6990 D_800E6990_cameraCtl;
extern void func_8004D714(void);

void func_8004D75C(void) {
    if (D_800E6990_cameraCtl.unk6A == 0) {
        func_8004D714();
        return;
    }
    D_800B8D80.unk25 = 0;
    D_800B8D80.unk26 = 0;
    D_800B8D80.unk20 = 0;
    D_800B8D80.unk29 = 1;
    D_800B8D80.unk24 = D_800E6990_cameraCtl.unk6A + 1;
}
