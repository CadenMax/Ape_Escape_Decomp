#include "ctx.h"

typedef struct Unk800E6990 {
    u8 pad0[0x32];
    u8 unk32;
    u8 pad33[0x3E - 0x33];
    u8 unk3E;
    u8 pad3F[2];
    u8 unk41;
} Unk800E6990;

extern Unk800E6990 D_800E6990_cameraCtl;

extern void Sound_PlaySE_800878D0(s32);
extern s32 func_8005DCA8(void);
extern s32 func_8005AB20(void);
extern void func_800489AC(void);

void func_800483B8(void) {
    if ((D_800E6990_cameraCtl.unk32 != 1) && (func_8005DCA8() != 0) && (D_800E6990_cameraCtl.unk3E == 0) && (D_800E6990_cameraCtl.unk41 == 0)) {
        if (func_8005AB20() != 0) {
            func_800489AC();
            return;
        }
        D_800E6990_cameraCtl.unk32 = 1;
        Sound_PlaySE_800878D0(4);
    }
}
