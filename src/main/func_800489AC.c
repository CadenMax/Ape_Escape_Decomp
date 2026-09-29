#include "ctx.h"

typedef struct Unk800E6990 {
    u8 pad0[0x2F];
    u8 unk2F;
    u8 pad30[0x11];
    u8 unk41;
} Unk800E6990;

extern Unk800E6990 D_800E6990_cameraCtl;
extern s32 func_8005DCA8(void);
extern void Sound_PlaySE_800878D0(s32);

void func_800489AC(void) {
    if ((D_800E6990_cameraCtl.unk2F == 0) && (D_800E6990_cameraCtl.unk41 == 0) && (func_8005DCA8() != 0)) {
        D_800E6990_cameraCtl.unk2F = 0xC;
        Sound_PlaySE_800878D0(0x30);
    }
}
