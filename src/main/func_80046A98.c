#include "ctx.h"

typedef struct Unk800E6990 {
    u8 unk00[0x3A];
    u8 unk3A;
    u8 unk3B;
    u8 unk3C;
} Unk800E6990;

extern Unk800E6990 D_800E6990_cameraCtl;
extern void func_800469B0(s32 arg0);

void func_80046A98(void) {
    if (D_800E6990_cameraCtl.unk3A != 0) {
        D_800E6990_cameraCtl.unk3A--;
        func_800469B0(D_800E6990_cameraCtl.unk3B);
        D_800E6990_cameraCtl.unk3B += D_800E6990_cameraCtl.unk3C;
    }
}
