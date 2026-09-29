#include "ctx.h"

extern void func_8004BB88(s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern u16 D_800AE9D0;
extern s32 D_800B4E04;

typedef struct {
    u8 pad00[0x30];
    u16 unk30;
    u8 pad32[0x0E];
    u8 unk40;
    u8 unk41;
} Struct800E6990;

extern Struct800E6990 D_800E6990_cameraCtl;

void func_8004BCBC(void) {
    u16 temp_v0;

    Sound_PlaySE_800878D0(0x52);
    temp_v0 = (D_800AE9D0 * 5) + 1;
    D_800AE9D0 = temp_v0;
    func_8004BB88(((temp_v0 >> 8) & 1) | 2, 0, 0);
    D_800E6990_cameraCtl.unk41 = 1;
    D_800E6990_cameraCtl.unk30 = 0;
    D_800E6990_cameraCtl.pad32[6] = 0;
    D_800B4E04 = 0;
}
