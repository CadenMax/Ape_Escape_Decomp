#include "ctx.h"

typedef struct {
    u8 pad[0x30];
    s16 unk30;
    u8 pad2[0xC];
    u8 unk3E;
    u8 pad3[2];
    u8 unk41;
} D_800E6990_t;

extern D_800E6990_t D_800E6990_cameraCtl;
extern u8 D_800AF210;

extern void func_8004BB88(s32, s32, s32);
extern void func_80048768(void);
extern void Sound_PlaySE_800878D0(s32);

void func_8004BC10(void) {
    func_8004BB88(4, 0, 0);
    D_800E6990_cameraCtl.unk41 = 1;
    D_800E6990_cameraCtl.unk30 = 0;
    func_80048768();
    D_800E6990_cameraCtl.unk3E = 1;
    D_800AF210 = 0x18;
    Sound_PlaySE_800878D0(9);
    Sound_PlaySE_800878D0(0xA);
}
