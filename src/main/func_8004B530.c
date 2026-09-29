#include "ctx.h"

typedef struct Unk800E6990 {
    u8 unk00[0x46];
    u8 unk46;
} Unk800E6990;

extern Unk800E6990 D_800E6990_cameraCtl;
extern void Sound_PlaySE_800878D0(s32);

void func_8004B530(void) {
    if (D_800E6990_cameraCtl.unk46 != 0) {
        D_800E6990_cameraCtl.unk46 = 0;
        Sound_PlaySE_800878D0(5);
    }
}
